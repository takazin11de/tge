"""Verify coloring, live ranges, spill pressure and the stack-only fallback."""
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

tool = Path(sys.argv[1] if len(sys.argv)>1 else "tge.exe").resolve()
runner = os.getenv("TGE_RUNNER")
source = """
static int inc(int x){return x+1;}
static int (*fn)(int)=inc;
static int args(int a,int b,int c,int d,int e,int f){
 return (a+b)*(c+d)+(e+f);
}
static double fp(double a,double b,double c,double d){
 return (a+b)*(c-d)+(a-c)*(b+d);
}
static int test(int a,int b,int c,int d){
 int x=(a+b)*((b+c)*((c+d)*(a+d)));
 int y=(a?b:c)+(b?c:d);
 int z=(a+b)+fn(c)+(d+b);
 return x+y+z;
}
int main(void){
 volatile int v=3;
 int a=v,b=4,c=5,d=6;
 if(test(a,b,c,d)!=6269)return 1;
 if(fp(a,b,c,d)!=-27.0)return 2;
 if(args(b,c,a,d,a+b,c+d)!=99)return 3;
 int total=0;
 for(int i=0;i<10;i++)total+=i%3?i:-i;
 if(total!=9)return 4;
 if((a+b)*((c+d)%7)+(a*d)/3!=34)return 5;
 return 42;
}
"""


def run(*args):
    subprocess.run([tool,*args],cwd=work,check=True,timeout=60)


def check():
    app=work/"app.exe"
    if runner or os.name=="nt":
        rc=subprocess.run(([runner] if runner else [])+[app],cwd=work,timeout=30).returncode
        if rc!=42:
            raise RuntimeError((label,rc))


with tempfile.TemporaryDirectory() as path:
    work=Path(path)
    (work/"case.c").write_text(source,encoding="ascii")
    for level in ("-O0","-O1","-O2"):
        sizes=[]
        for flag in ("-fno-graph-coloring","-fgraph-coloring"):
            label=(level,flag)
            run("cc",level,flag,"-c","case.c","-o","case.o")
            obj=(work/"case.o").read_bytes()
            sizes.append(struct.unpack_from("<I",obj,36)[0])
            run("link","case.o","-o","app.exe")
            check()
        print(level,".text bytes (stack, coloring)",*sizes)
        if not (sizes[0]==sizes[1] if level=="-O0" else sizes[1]<sizes[0]):
            raise RuntimeError((level,sizes))
    label="IR"
    run("cfront","case.c","-o","case.ir")
    run("genobj","-O2","case.ir","-o","case.o")
    run("link","--gc-sections","case.o","-o","app.exe")
    check()
print("Register coloring OK")
