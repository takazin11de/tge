"""Win64 128-bit arithmetic, XMM0 returns and staged code generation."""
from pathlib import Path
import os, subprocess, tempfile
from random import Random
from verify_ucrt import check

root=Path(__file__).resolve().parents[1]
runner=[os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
def build(*args,reject=False):
    proc=subprocess.run(runner+[str(root/'tge.exe'),*args],cwd=work,timeout=90,check=not reject)
    if reject and proc.returncode!=1:raise RuntimeError(f'expected diagnostic for {args}')

def run(label):
    exe=work/'wide.exe'
    if check(exe):raise RuntimeError('unexpected DLL import for freestanding __int128')
    rc=subprocess.run(runner+[str(exe)],cwd=work,timeout=30).returncode
    if rc!=42:raise RuntimeError(f'{label} failed with exit {rc}')
    print(label,'OK',flush=True)

def lit(v):
    return f'(((U){(v>>64)&((1<<64)-1)}ULL<<64)|(U){v&((1<<64)-1)}ULL)'

def vectors():
    rng=Random(124)
    for batch in range(8):
        src=['typedef unsigned __int128 U; typedef __int128 I;']
        for i in range(8):
            k=batch*8+i
            a=rng.getrandbits(128)
            b=rng.getrandbits(1+k*2) or 1
            n=[0,1,31,63,64,65,95,127][i]
            x=a-(1<<128) if a>>127 else a
            y=-b if i&1 else b
            q=abs(x)//abs(y)*(-1 if (x<0)!=(y<0) else 1)
            checks=[('a+b',a+b),('a-b',a-b),('a*b',a*b),('a/b',a//b),('a%b',a%b),
                    ('a<<n',a<<n),('a>>n',a>>n),('x>>n',x>>n),('x/y',q),('x%y',x-q*y)]
            src.append(f'static int f{i}(void){{volatile U a={lit(a)},b={lit(b)};volatile I x=(I)a,y=(I){lit(y)};volatile int n={n};')
            for j,(op,result) in enumerate(checks):
                src.append(f'if((U)({op})!={lit(result)})return {100+10*i+j};')
            src.append('return 0;}')
        src.append('int main(void){int r;')
        src.extend(f'r=f{i}();if(r)return r;' for i in range(8))
        src.append('return 42;}')
        yield '\n'.join(src)+'\n'

if __name__=='__main__':
    with tempfile.TemporaryDirectory() as tmp:
        work=Path(tmp)
        basic=root/'tests/int128.c'
        more=root/'tests/int128_more.c'
        peer=root/'tests/int128_peer.c'
        for opt in ('-O0','-O2'):
            for files in [(basic,),(more,peer)]:
                build('cc','-ffreestanding',opt,*files,'-o','wide.exe')
                run(files[0].name+' '+opt)
            for i,code in enumerate(vectors()):
                (work/'vector.c').write_text(code,encoding='ascii')
                build('cc',opt,'-ffreestanding','vector.c','-o','wide.exe')
                run(f'wide vector {i} {opt}')
        build('cc','-O2','-c',more,'-o','main.o')
        build('cfront',peer,'-o','peer.ir')
        build('genobj','-O2','peer.ir','-o','peer.o')
        build('archive','-o','libpeer.a','peer.o')
        build('link','main.o','libpeer.a','-o','wide.exe')
        run('wide COFF + IR + archive')
        for expr in ['unsigned signed __int128 x;', 'long __int128 x;',
                     'static_assert(((__int128)1<<128)==0);',
                     'static_assert(((__int128)1/0)==0);',
                     'void f(void){__int128 x;double *p=&x;}']:
            (work/'bad.c').write_text(expr,encoding='ascii')
            build('cc','-fsyntax-only','bad.c',reject=True)
