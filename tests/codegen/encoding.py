"""Compact x64 encoding, branch relaxation and relocation regressions."""
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

tool = Path(sys.argv[1] if len(sys.argv)>1 else "tge.exe").resolve()
runner = os.getenv("TGE_RUNNER")
source = """
typedef unsigned long long U64;
typedef long long I64;
volatile U64 global;
volatile unsigned int small;
volatile signed char sc;
volatile unsigned short us;
static U64 plus(U64 x){return x+127;}
static I64 negative(I64 x){return x-128;}
static unsigned mask(unsigned x){return x & 0x80000000U;}
static U64 wide(U64 x){return x+0xffffffffULL;}
static U64 large(U64 x){return x^0x1122334455667788ULL;}
static int signed_cmp(int x){return x < -128 ? 31 : 11;}
static int unsigned_cmp(unsigned x){return x >= 0x80000000U ? 7 : 3;}
static int mixed(int x){return (x+123)*(x-7);}
static int shift(int x){return (x >> 3) + (x << 1);}
static unsigned ushift(unsigned x){return (x >> 31) | (x << 1);}
static int local_memory(int x){
 volatile int a=x;
 volatile unsigned char b=255;
 volatile long long c=-128;
 volatile unsigned short d=65535;
 a=123;
 c=-2147483648LL;
 return a+(int)b+(c==-2147483648LL)+(int)d;
}
int peer(int x);
static int near_branch(int x){if(x==0)return 12;return peer(x);}
static int far_branch(int x){
 if(x){
 /* long forward branch with RIP-relative relocations after each update */
 LONG_BODY
 }
 return peer(10);
}
static int loop(int n){
 int result=0;
 while(n>0){result+=peer(n);--n;}
 return result;
}
int main(void){
 if(plus(80)!=207||negative(-5)!=-133)return 1;
 if(mask(0xffffffffU)!=0x80000000U||mask(0x7fffffffU)!=0)return 2;
 if(wide(1)!=0x100000000ULL||large(0)!=0x1122334455667788ULL)return 3;
 if(signed_cmp(-129)!=31||signed_cmp(-128)!=11)return 4;
 if(unsigned_cmp(0x80000000U)!=7||unsigned_cmp(0x7fffffffU)!=3)return 5;
 if(mixed(10)!=399||shift(24)!=51||ushift(0x80000000U)!=1)return 6;
 if(local_memory(17)!=65914)return 7;
 global=0x123456789abcdef0ULL;small=0xffffffffU;sc=-120;us=65535;
 if(global!=0x123456789abcdef0ULL||small!=0xffffffffU||sc!=-120||us!=65535)return 8;
 global=42; // a RIP displacement cannot use REL32 with trailing imm32
 if(global!=42)return 9;
 if(near_branch(0)!=12||near_branch(10)!=12||far_branch(0)!=12)return 10;
 if(global!=42||far_branch(1)!=12||global!=42+40)return 11;
 if(loop(4)!=18)return 12;
 return 42;
}
""".replace("LONG_BODY", "\n".join("global=global+1;" for _ in range(40)))

def run(*args):
    p = subprocess.run([tool,*args],cwd=work,capture_output=True,timeout=90)
    if p.returncode:
        raise RuntimeError((args,p.returncode,p.stdout,p.stderr))

def execute(label,native_only=False):
    if os.name!="nt" and (native_only or not runner):
        return
    p=subprocess.run(([runner] if runner else [])+[work/"app.exe"],cwd=work,timeout=30)
    if p.returncode!=42:
        raise RuntimeError((label,p.returncode))

def text(path):
    b=path.read_bytes()
    off = 20
    assert b[off:off+5]==b".text"
    size,raw=struct.unpack_from("<II",b,off+16)
    return b[raw:raw+size]

with tempfile.TemporaryDirectory() as d:
    work=Path(d)
    (work/"case.c").write_text(source,encoding="ascii")
    (work/"peer.c").write_text("int peer(int x){return x+2;}\n")
    opt_sizes={}
    for level in ("-O0","-O1","-O2"):
        for flag in ("-fno-compact-code","-fcompact-code"):
            label=(level,flag)
            run("cc",level,flag,"-c","case.c","-o","case.o")
            run("cc",level,flag,"-c","peer.c","-o","peer.o")
            opt_sizes[label]=len(text(work/"case.o"))
            run("link","case.o","peer.o","-o","app.exe")
            execute(label)
        a,b=[opt_sizes[(level,f)] for f in ("-fno-compact-code","-fcompact-code")]
        print(level,".text bytes (original, compact)",a,b)
        assert (b==a if level=="-O0" else b<a)
    # Inspect individual encodings. Full-function sizes include the prologue.
    probes=[
        ("int f(void){return 42;}","b82a000000"),
        ("long long f(void){return -1;}","48c7c0ffffffff"),
        ("unsigned long long f(void){return 0x123456789abcdef0ULL;}","48b8f0debc9a78563412"),
        ("unsigned long long f(unsigned long long a){return a+127;}","4883c07f"),
        ("unsigned long long f(unsigned long long a){return a+128;}","480580000000"),
        ("unsigned long long f(unsigned long long a){return a*11;}","486bc00b"),
        ("unsigned long long f(unsigned long long a){return a<<9;}","48c1e009"),
        ("int f(int a){if(a<7)return 1;return 2;}","7d"),
    ]
    for src,pattern in probes:
        (work/"probe.c").write_text(src)
        run("cc","-O2","-fno-direct-register-code","-fno-copy-coalescing","-c","probe.c","-o","probe.o")
        code=text(work/"probe.o")
        assert bytes.fromhex(pattern) in code,(src,code.hex())
    # Both displacements: branch relaxation must leave distant targets near.
    (work/"probe.c").write_text("volatile int g;int f(int n){if(n){"+("g++;"*80)+"}return g;}")
    run("cc","-O2","-c","probe.c","-o","probe.o")
    assert any(x in text(work/"probe.o") for x in (b"\x0f\x84",b"\x0f\x85"))
    # Also exercise direct PE, stack-only allocation, serialized IR and archive.
    run("cc","-O2","-fno-graph-coloring","case.c","peer.c","-o","app.exe")
    execute("direct, stack only")
    run("cfront","-O2","case.c","-o","case.ir")
    run("genobj","-O2","case.ir","-o","case.o")
    run("archive","-o","libpeer.a","peer.o")
    run("link","case.o","libpeer.a","-o","app.exe")
    execute("serialized IR")
    # Static TLS fixups after relaxable branches. Execute where the native
    # Windows loader provides GS-based TLS; the Linux harness only compiles it.
    (work/"tls.c").write_text("thread_local int tls=39;int main(void){if(tls==39)tls+=3;return tls;}\n")
    run("cc","-O2","-c","tls.c","-o","tls.o")
    run("link","tls.o","-o","app.exe")
    execute("TLS branch and relocations",native_only=True)
print("Compact AMD64 encodings, branch relaxation and relocations OK")
