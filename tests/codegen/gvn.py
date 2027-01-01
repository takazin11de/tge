"""Check value reuse and barriers in the printed IR and in generated code."""
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

tool = Path(sys.argv[1] if len(sys.argv)>1 else "tge.exe").resolve()
runner = [os.environ["TGE_RUNNER"]] if os.environ.get("TGE_RUNNER") else []
source = """
int mutate(int *p);
int local(int a,int b){return (a+b)*(b+a);}
int chain(int a,int b){return ((a+b)*11)^((b+a)*11);}
int branch(int a,int b,int c){int x=a*b;if(c)return x+b*a;return x;}
int siblings(int a,int b,int c){if(c)return a*b+1;return a*b+2;}
int order(int a,int b){return (a-b)*(b-a);}
int widths(int x){return (x>>1)==((unsigned)x>>1);}
int reads(int *p){return *p+*p;}
int observed(volatile int *p){return *p+*p;}
int atomic_read(_Atomic int *p){return *p+*p;}
int alias(int *p,int *q){int x=*p;*q=7;return x+*p;}
int call(int *p){int x=*p;mutate(p);return x+*p;}
int join(int *p,int c){int x=*p;if(c)*p=10;return x+*p;}
int loop(int n,int a,int b){
 int s=a*b;
 for(int i=0;i<n;i++){int t=i+a;s+=(i+a)*t+a*b;}
 return s;
}
int cycle(int n,int x,int y){
 while(n--){int t=x;x=y;y=t;}
 return (x-y)*(x-y);
}
#pragma STDC FENV_ACCESS ON
double strict(double a,double b){return (a/b)+(a/b);}
#pragma STDC FENV_ACCESS OFF
int main(void){
 if(local(3,4)!=49||chain(2,5)!=0)return 1;
 if(branch(3,4,0)!=12||branch(3,4,1)!=24)return 2;
 if(siblings(3,4,0)!=14||siblings(3,4,1)!=13)return 3;
 if(order(4,6)!=-4||widths(-2)!=0)return 4;
 int x=4;
 if(reads(&x)!=8||observed(&x)!=8)return 5;
 if(alias(&x,&x)!=11||call(&x)!=19)return 6;
 if(join(&x,0)!=24||join(&x,1)!=22)return 7;
 if(loop(4,2,3)!=84||cycle(3,7,4)!=9)return 8;
 if(strict(6.0,3.0)!=4.0)return 9;
 return 42;
}
"""
def run(*args):
    p=subprocess.run([tool,*args],cwd=work,capture_output=True,timeout=90)
    if p.returncode:
        raise RuntimeError((args,p.returncode,p.stdout,p.stderr))
    return p.stdout.decode(errors="replace")

def execute(mode):
    if os.name=="nt" or runner:
        rc=subprocess.run(runner+[work/"app.exe"],cwd=work,timeout=30).returncode
        assert rc==42,(mode,rc)

with tempfile.TemporaryDirectory() as d:
    work=Path(d)
    (work/"main.c").write_text(source,encoding="ascii")
    (work/"peer.c").write_text("int mutate(int *p){return *p+=5;}\n",encoding="ascii")
    run("cc","-O2","-c","peer.c","-o","peer.o")
    for local,global_ in ((False,False),(True,False),(False,True),(True,True)):
        flags=["-fcse" if local else "-fno-cse","-fgvn" if global_ else "-fno-gvn"]
        ir=run("cc","-O2","-ir",*flags,"-c","main.c","-o","main.o")
        blocks=dict(re.findall(r"(?m)^(\w+):\r?\n((?: [^\n]*\n)*)",ir))
        def check(name,op,count):
            assert blocks[name].count(" = "+op+" ")==count,(flags,name,blocks[name])
        check("local","+",1 if local else 2)
        check("chain","*",1 if local else 2)
        check("branch","*",1 if global_ else 2)
        check("siblings","*",2)
        check("order","-",2)
        check("reads","load",1 if local else 2)
        for name in ("observed","atomic_read","alias","call","join"):
            check(name,"load",2)
        check("strict","/",2)
        run("link","main.o","peer.o","-o","app.exe")
        execute(flags)
    for front in ("-O0","-O2"):
        run("cfront",front,"main.c","-o","main.ir")
        run("genobj","-O2","main.ir","-o","main.o")
        run("link","--gc-sections","main.o","peer.o","-o","app.exe")
        execute(front)
    output=run("cc","-O2","-fgvn-report","main.c","peer.c","-o","app.exe")
    assert re.search(r"global=[1-9]",output) and re.search(r"loads=[1-9]",output)
    execute("default")
print("Local CSE, dominator GVN, memory barriers and staged SSA OK")
