"""Run generated binaries and check both optimization and diagnostic controls."""
import os
from pathlib import Path
import random
import struct
import subprocess
import tempfile

tool=Path(__file__).resolve().parents[2]/'tge.exe'
runner=[os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []

def invoke(*args,bad=False):
    r=subprocess.run([tool,*args],cwd=work,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=90)
    if r.returncode!=int(bad):
        raise RuntimeError((args,r.returncode,r.stdout[:500]))
    return r.stdout

def executable():
    result=subprocess.run(runner+[str(work/'app.exe')],cwd=work,timeout=30)
    if result.returncode!=42:raise RuntimeError((label,result.returncode))

def text_bytes(source,level):
    src.write_text(source,encoding='ascii')
    invoke('cc',level,'-fno-compact-code','-c','test.c','-o','test.o')
    data=(work/'test.o').read_bytes()
    if data[20:25]!=b'.text':raise RuntimeError('missing .text')
    size,start=struct.unpack_from('<II',data,36)
    return data[start:start+size]

def literal(x,t):
    return f'(({t})0x{x&((1<<64)-1):x}ULL)'

def arithmetic(width,signed):
    t=('' if signed else 'unsigned ')+('int' if width==32 else 'long long')
    lo=-(1<<(width-1)) if signed else 0
    hi=(1<<(width-int(signed)))-1
    rng=random.Random(width+int(signed))
    ds=[1,2,3,4,5,7,8,10,13,31,37,63,97,1024,65537,hi-1,hi]
    if signed:ds.extend([-1,-2,-3,-7,-8,-10,-37,lo,lo+1])
    else:ds.extend([1<<(width-1),(1<<(width-1))+1])
    ds.extend(rng.randint(1,hi) for _ in range(8))
    lines=['int main(void){',t+' x;']
    for d in ds:
        values=[lo,lo+1,hi,hi-1,0,1,d-1,d,d+1]+[rng.randint(lo,hi) for _ in range(4)]
        for x in values:
            if not lo<=x<=hi or (signed and x==lo and d==-1):continue
            q=abs(x)//abs(d)*(-1 if (x<0)!=(d<0) else 1)
            lines.append(f'x={literal(x,t)};')
            for op,v in [('/',q),('%',x-q*d)]:
                lines.append(f'if(x {op} {literal(d,t)} != {literal(v,t)})return {1+len(lines)%39};')
    return '\n'.join(lines+['return 42;}'])

with tempfile.TemporaryDirectory() as tmp:
    work=Path(tmp)
    src=work/'test.c'
    label='instructions'
    for expr,signature in [('x*3','488d0440'),('x*5','488d0480'),('x*9','488d04c0'),
                           ('x*16','48c1e004'),('x/8','48c1e803'),('x/7','49f7e2'),
                           ('x/10','49f7e2'),('x%16','48250f000000'),('x*11','490fafc2')]:
        code='unsigned long long f(unsigned long long x){return '+expr+';}'
        if bytes.fromhex(signature) not in text_bytes(code,'-O2'):raise RuntimeError(expr)
    folded=text_bytes('int f(int x){return (x?6:6)*7;}','-O1')
    if b'\x48\xb8'+struct.pack('<Q',42) not in folded:
        raise RuntimeError('constant folding across join')
    div='long long f(long long x){return x/7;}'
    for level in ['-O0','-O1','-O2']:
        if (bytes.fromhex('49f7fa') in text_bytes(div,level))!=(level!='-O2'):
            raise RuntimeError(('idiv',level))
    for width in [32,64]:
        for signed in [False,True]:
            src.write_text(arithmetic(width,signed),encoding='ascii')
            for level in ['-O0','-O1','-O2']:
                label=width,signed,level
                invoke('cc',level,'test.c','-o','app.exe')
                executable()
    label='side effects, signed rounding, folding and separate IR'
    src.write_text('''int calls;
int bump(void){calls++;return 17;}
int folded(int x){return (x?6:6)*7;}
int main(void){
  int x=-37;
  if(x/8!=-4 || x%8!=-5 || x/-7!=5 || x%-7!=-2)return 1;
  if(bump()*0!=0 || calls!=1)return 2;
  if(x*3!=-111 || 5*x!=-185 || x*9!=-333 || x*11!=-407)return 3;
  if(7.5/2.0!=3.75)return 4;
  return folded(x);
}''',encoding='ascii')
    invoke('cc','-O2','test.c','-o','app.exe')
    executable()
    invoke('cfront','-O1','test.c','-o','test.ir')
    invoke('genobj','-O2','test.ir','-o','test.o')
    invoke('link','test.o','-o','app.exe')
    executable()
    src.write_text('''int g;
int f(int x,unsigned y){
 int unused=0; int g=x; if(g<y)return g/0;return x<<32;
}''',encoding='ascii')
    def warnings(*flags,bad=False):
        return invoke('cc','-fsyntax-only',*flags,'test.c',bad=bad)
    tags=['unused-variable','shadow','sign-compare','div-by-zero','shift-count-overflow']
    report=warnings('-Wall','-Wextra')
    for tag in tags:
        if ('[-W'+tag+']').encode() not in report:raise RuntimeError((tag,report))
    if b'unused-variable' in warnings('-Wall','-Wno-unused-variable'):raise RuntimeError('suppression')
    warnings('-Wall','-Werror',bad=True)
    warnings('-Wall','-Werror','-Wno-error')
    warnings('-Wall','-Werror','-w')
    warnings('-O9',bad=True)
    warnings('-Wbad-option',bad=True)
    src.write_text('int main(void){[[maybe_unused]] int tmp=3;return 42;}',encoding='ascii')
    warnings('-Wall','-Wextra','-Werror')
    print('Integer constant folding, x64 instructions, division, remainder and warnings OK')
