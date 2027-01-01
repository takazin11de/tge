"""Direct GPR/XMM code and conservative copy coalescing regression."""
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from verify_unwind import inspect

tool = Path(sys.argv[1] if len(sys.argv)>1 else "tge.exe").resolve()
runner = os.getenv("TGE_RUNNER")

# Many pointers live across a call, forcing extended/base registers and
# spills. Read and store bytes through them, including R12/R13/RBP/RSI/RDI.
pointer_case = (
    "int pointers(unsigned char *p, int n){\n"
    + "".join(f"unsigned char *p{i}=p+{i};\n" for i in range(15))
    + "int v=leaf(n);\n"
    + "".join(f"*p{i}=(unsigned char)(*p{i}+v+{i});\n" for i in range(15))
    + "return " + "+".join(f"*p{i}" for i in range(15)) + ";}\n"
)

source = """
int leaf(int);
float fppeer(float);
double fppeer64(double);
volatile long long global;
long long f(long long a,long long b,long long c,long long d){
 long long x=a+b;
 long long y=x*(c+d);
 return y + (x-c) - (a*b);
}
long long narrow(long long a,long long b,int s){
 short x=(short)a;
 unsigned char y=(unsigned char)b;
 int z=(int)(a*b);
 return (x+y)*(long long)(z>>s)+(a^b);
}
long long choose4(long long a,long long b,int c){
 long long x;if(c)x=a;else x=b;return x*3+c;
}
long long shifts(long long a,int n){
 return (a>>n) + ((unsigned long long)a<<n);
}
unsigned int wrap(unsigned int a,unsigned int b){
 return (a+0xffffffffU)*(b+7U) ^ (a|b);
}
unsigned long long lea64(unsigned long long a,unsigned long long b){
 return (a+127)*9+(b-128)*5+(a+b);
}
_BitInt(17) bits(_BitInt(17) a,_BitInt(17) b){
 return (a+b)*3;
}
int branches(long long a,long long b,int c){
 if(a<b&&b>0)return c+1;
 if(a==b)return c+2;
 return c-3;
}
int memory(int *p,int *q,int n){
 int v=*p;*q=v+n;return *q+*p;
}
double fp(double a,double b,double c,double d){
 return (a+b)*(c-d)+(a-c)*(b+d);
}
float fps(float a,float b,float c){
 return (fppeer(a)+b)*(c-fppeer(b));
}
double fps64(double a,double b){
 return (fppeer64(a)-b)*(fppeer64(b)+a);
}
double fp_memory(double *p,double *q){
 double a=*p;*q=a*2.0;return *q+a;
}
int comparisons(double x,double y){
 return (x==y)+2*(x!=y)+4*(x<y)+8*(x<=y)+16*(x>y)+32*(x>=y);
}
int comparisonsf(float x,float y){
 return (x==y)+2*(x!=y)+4*(x<y)+8*(x<=y)+16*(x>y)+32*(x>=y);
}
""" + pointer_case + """
int main(void){
 if(f(2,3,4,5)!=40)return 1;
 if(narrow(-19,8,2)!=391)return 2;
 if(choose4(7,11,1)!=22||choose4(7,11,0)!=33)return 3;
 if(shifts(-16,2)!=-68)return 4;
 if(wrap(0xffffffffU,2)!=17)return 5;
 if(lea64(10,200)!=1803)return 6;
 if(bits(60000,10000)!=-52144)return 7;
 if(branches(2,3,10)!=11||branches(3,3,10)!=12||branches(4,3,10)!=7)return 8;
 int p=9,q=0;
 if(memory(&p,&q,7)!=25||q!=16)return 9;
 global=45;if(global+f(2,3,4,5)!=85)return 10;
 if(fp(3.0,4.0,5.0,6.0)!=-27.0)return 11;
 if(fps(3.0f,2.0f,8.0f)!=30.0f||fps64(3.0,2.0)!=12.0)return 12;
 double db=4.0,dc=0.0;if(fp_memory(&db,&dc)!=12.0||dc!=8.0)return 13;
 union {unsigned long long u;double v;} nan={.u=0x7ff8000000000001ULL};
 union {unsigned int u;float v;} nanf={.u=0x7fc00001U};
 if(comparisons(2.0,3.0)!=14||comparisons(3.0,2.0)!=50||
    comparisons(2.0,2.0)!=41||comparisons(nan.v,1.0)!=2||
    comparisons(1.0,nan.v)!=2)return 14;
 if(comparisonsf(2.0f,3.0f)!=14||comparisonsf(3.0f,2.0f)!=50||
    comparisonsf(-0.0f,0.0f)!=41||comparisonsf(nanf.v,1.0f)!=2)return 15;
 unsigned char arr[15]={0};
 if(pointers(arr,10)!=270)return 16;
 for(int i=0;i<15;i++)if(arr[i]!=i+11)return 17;
 return 42;
}
"""
peer = "int leaf(int x){return x+1;}\nfloat fppeer(float x){return x+1.0f;}\ndouble fppeer64(double x){return x+1.0;}\n"

def run(*args):
    p=subprocess.run([tool,*args],cwd=work,timeout=120,capture_output=True)
    if p.returncode:
        raise RuntimeError((args,p.returncode,p.stdout,p.stderr))
    return p.stdout.decode(errors="replace")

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
    run("cc","-O2","-c","peer.c","-o","peer.o")
    sizes={}
    for direct,coalesce in ((False,False),(True,False),(False,True),(True,True)):
        flags=("-fdirect-register-code" if direct else "-fno-direct-register-code",
               "-fcopy-coalescing" if coalesce else "-fno-copy-coalescing")
        output=run("cc","-O2","-fregalloc-report",*flags,"-c","case.c","-o","case.o")
        sizes[direct,coalesce]=text_size(work/"case.o")
        print(flags,".text",sizes[direct,coalesce])
        if direct and coalesce:
            match=re.search(r"coalesce \S*choose4 matched=(\d+)->(\d+) copies=(\d+)->(\d+)",output)
            assert match and int(match[4])>int(match[3]),output
            print(match[0])
        run("link","case.o","peer.o","-o","app.exe")
        execute(flags)
        inspect(work/"app.exe")
    assert sizes[True,True]<sizes[False,False],sizes
    assert sizes[True,False]<sizes[False,False],sizes
    assert sizes[True,True]<sizes[True,False],sizes
    # Direct and staged pipelines, both optimization levels.
    for mode in ("-O1","-O2"):
        run("cc",mode,"case.c","peer.c","-o","app.exe")
        execute(mode)
    run("cfront","-O2","case.c","-o","case.ir")
    run("genobj","-O2","case.ir","-o","case.o")
    run("archive","-o","libpeer.a","peer.o")
    run("link","--gc-sections","case.o","libpeer.a","-o","app.exe")
    execute("serialized IR")
    inspect(work/"app.exe")
print("Direct register generation, coalescing, spills and IEEE comparisons OK")
