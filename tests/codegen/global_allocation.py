"""Whole-function coloring: CFG paths, call clobbers, spills and unwind."""
import os
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from verify_unwind import inspect

tool = Path(sys.argv[1] if len(sys.argv)>1 else "tge.exe").resolve()
runner = os.getenv("TGE_RUNNER")


def pressure(n, kind, name, suffix, callee):
    # Right association keeps all left operands live over the final call.
    expr = callee
    for i in range(n, 0, -1):
        expr = "(x+"+str(i)+suffix+")+("+expr+")"
    return f"{kind} {name}({kind} x){{return {expr};}}\n"


source = """
int leaf(int x);
double fp_leaf(double x);
int six(int,int,int,int,int,int);
static int (*indirect)(int)=leaf;
static int branch(int a,int b){
 return (a*7)+(b?indirect(a):indirect(b));
}
static int loop(int a,int n){
 int invariant=a*5+1;
 int sum=0;
 for(int i=0;i<n;i++){if(i%2)sum+=leaf(i);else sum-=leaf(i);}
 return invariant+sum;
}
static int jump(int a,int n){
 int x=a+9;
 if(n)goto next;
 a=leaf(a);
 next:
 switch(n){case 1:a+=leaf(4);break;case 2:a+=leaf(5);break;default:break;}
 return x+a;
}
static double fp_branch(double a,int b){
 return (a+2.0)*(b?fp_leaf(a):fp_leaf(a+1.0));
}
static int recurse(int n){
 if(n<=1)return 1;
 return n*recurse(n-1);
}
static int wide_args(int x){
 return (x+10)+six(x+1,x+2,x+3,x+4,x+5,leaf(x));
}
static long long divs(long long x){
 return (x+5)*((x/7)+(x%13));
}
static int far_frame(int a){
 volatile char buf[530000];
 buf[529999]=3;
 return (a+7)+leaf(a)+buf[529999];
}
""" + pressure(18,"int","pressure_gp","","leaf(x)") + pressure(14,"double","pressure_fp",".0","fp_leaf(x)") + """
int main(void){
 if(branch(3,0)!=23||branch(3,1)!=26)return 1;
 if(loop(8,6)!=44||loop(8,0)!=41)return 2;
 if(jump(3,0)!=17||jump(3,1)!=21||jump(3,2)!=22)return 3;
 if(fp_branch(3.0,0)!=30.0||fp_branch(3.0,1)!=25.0)return 4;
 if(recurse(6)!=720||wide_args(2)!=41)return 5;
 if(divs(100)!=2415||far_frame(7)!=26)return 6;
 if(pressure_gp(3)!=230||pressure_fp(3.0)!=152.0)return 7;
 return 42;
}
"""
peer = """
int leaf(int x){return x+2;}
double fp_leaf(double x){return x+2.0;}
int six(int a,int b,int c,int d,int e,int f){return a+b+c+d+e+f;}
"""


def run(*args):
    p=subprocess.run([tool,*args],cwd=work,capture_output=True,timeout=120)
    if p.returncode:
        raise RuntimeError((args,p.returncode,p.stdout,p.stderr))


def execute(label):
    if runner or os.name=="nt":
        rc=subprocess.run(([runner] if runner else [])+[work/"app.exe"],cwd=work,timeout=45).returncode
        assert rc==42,(label,rc)


def text_size(path):
    return struct.unpack_from("<I",path.read_bytes(),36)[0]


with tempfile.TemporaryDirectory() as d:
    work=Path(d)
    (work/"case.c").write_text(source,encoding="ascii")
    (work/"peer.c").write_text(peer,encoding="ascii")
    run("cc","-O2","-flocal-register-allocation","-c","peer.c","-o","peer.o")
    run("archive","-o","libpeer.a","peer.o")
    for mode in ("-fno-graph-coloring","-flocal-register-allocation","-fglobal-register-allocation"):
        run("cc","-O2",mode,"-c","case.c","-o","case.o")
        print(mode,".text",text_size(work/"case.o"))
        run("link","--gc-sections","case.o","libpeer.a","-o","app.exe")
        execute(mode)
        totals=inspect(work/"app.exe")
        if mode=="-fglobal-register-allocation":
            assert totals["gp"] and totals["simd"] and totals["far"],totals
        else:
            assert not totals["gp"] and not totals["simd"],totals
    run("cfront","-O2","case.c","-o","case.ir")
    run("genobj","-O2","case.ir","-o","case.o")
    run("link","--gc-sections","case.o","libpeer.a","-o","app.exe")
    execute("serialized IR")
    inspect(work/"app.exe")
    # New unwinding info on a directly generated PE as well as split COFF.
    run("cc","-O2","case.c","peer.c","-o","app.exe")
    execute("direct PE")
    inspect(work/"app.exe")
print("Whole-function coloring and nonvolatile unwind OK")
