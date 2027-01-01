"""Exercise register shuffles, spill lifetimes, tail transfers and safe ICF."""
import os
from pathlib import Path
import re
import struct
import subprocess
import tempfile
from verify_unwind import inspect

tool = Path('tge.exe').resolve()
runner = os.getenv('TGE_RUNNER')
source = """
int left(int x){return x+10;}
int right(int x){return x+10;}
int pa(int x){return x+10;}
int pb(int x){return x+10;}
int (*volatile ptrs[2])(int)={pa,pb};
int mix(int a,int b,int c,int d){return a+10*b+100*c+1000*d;}
int shuffle(int a,int b,int c,int d){return mix(d,c,b,a);}
int repeat(int a,int b,int c,int d){return mix(c,d,c,d);}
int via(int (*f)(int,int,int,int),int a,int b,int c){return f(c,a,b,c);}
double fp(double a,int b,float c,int d){return a+b+c+d;}
double fp2(double a,int b,float c,int d){return fp(c,d,a,b);}
int leaf(int x){return x+1;}
int wide(int a,int b,int c,int d,int e){return a+b+c+d+e;}
int fifth(int n){return wide(n,n+1,n+2,n+3,n+4);}
int deref(int *x){return *x;}
int address(int a){int x=a+1;return deref(&x);}
int pressure(int x){
"""
for phase in range(2):
    source += '{' + ''.join(f'int v{i}=x+{i};' for i in range(18))
    source += 'x=leaf(x);x+=' + '+'.join(f'v{i}' for i in range(18)) + ';}\n'
source += """
return x;}
int main(void){
 if(left(1)+right(2)!=23||ptrs[0]==ptrs[1]||ptrs[1](3)!=13)return 1;
 if(shuffle(1,2,3,4)!=1234||repeat(1,2,3,4)!=4343)return 2;
 if(via(mix,1,2,3)!=3213||fp2(1.25,2,3.5f,4)!=10.75)return 3;
 if(fifth(2)!=20||address(5)!=6||pressure(1)!=3441)return 4;
 return 42;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    wd=Path(tmp)
    (wd/'case.c').write_text(source,encoding='ascii')
    def run(*args):
        return subprocess.check_output([tool,*args],cwd=wd,timeout=60).decode()
    def check():
        exe=wd/'case.exe'
        inspect(exe)
        p=subprocess.run(([runner] if runner else [])+[exe],cwd=wd,timeout=20)
        assert p.returncode==42,p.returncode
    def symbols():
        b=(wd/'case.exe').read_bytes()
        start,n=struct.unpack_from('<II',b,140)
        return {b[p:p+8].rstrip(b'\0'):struct.unpack_from('<I',b,p+8)[0]
                for p in range(start,start+18*n,18) if b[p]}
    for mode in ('none','safe'):
        log=run('cc','-O2','-fregalloc-report','--gc-sections','--icf='+mode,'case.c','-o','case.exe')
        check()
        s=symbols()
        assert (s[b'left']==s[b'right'])==(mode=='safe')
        assert s[b'pa']!=s[b'pb']
        m=re.search(r'spill-slots pressure values=(\d+) slots=(\d+)',log)
        assert m and int(m[1])>int(m[2]),log
    run('cc','-O2','-fno-abi-colors','-fno-optimize-sibling-calls','-fno-spill-reuse','case.c','-o','case.exe')
    check()
    run('cc','-O2','-c','case.c','-o','case.o')
    run('link','--icf=safe','case.o','-o','case.exe')
    check()
    assert symbols()[b'left']==symbols()[b'right']
    (wd/'tail.c').write_text('int f(int);int g(int x){return f(x);}',encoding='ascii')
    for flag,opcode in [('-foptimize-sibling-calls',0xe9),('-fno-optimize-sibling-calls',0xe8)]:
        run('cc','-O2',flag,'-c','tail.c','-o','tail.o')
        b=(wd/'tail.o').read_bytes()
        raw,rel=struct.unpack_from('<II',b,40)
        assert b[raw+struct.unpack_from('<I',b,rel)[0]-1]==opcode
print('Win64 argument shuffles, spill reuse, tail calls and safe ICF OK')
