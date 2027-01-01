"""Check weighted spill selection on hot/cold IR values and linked code."""
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile
from verify_unwind import inspect

tool = Path(sys.argv[1] if len(sys.argv)>1 else "tge.exe").resolve()
runner = os.getenv("TGE_RUNNER")


def hot_cold(n):
    # The early values are used inside a nested loop. All cold values
    # remain live across the calls, but are read only after the loop.
    return (
        f"int hot{n}(int a,int n){{int hot=a+1; int hot2=a+3;\n"
        + "".join(f"int cold{i}=a+{i+10};\n" for i in range(n))
        + "int sum=0; for(int i=0;i<n;i++){for(int j=0;j<3;j++){"
          "sum+=leaf(hot)+hot2+j;}}\n"
        + "return sum+" + "+".join(f"cold{i}" for i in range(n)) + ";}\n"
    )


def expected(n, a, iterations):
    return iterations*3*(2*a+6)+sum(a+i+10 for i in range(n))


def frequent(n):
    # Repeated reads without nesting should affect the estimated cost too.
    code = "int frequent(int x){int hot=x+2;\n"
    code += "".join(f"int f{i}=x+{i+10};\n" for i in range(n))
    code += "int r=0;" + "r+=leaf(hot);"*10
    return code + "return r+" + "+".join(f"f{i}" for i in range(n)) + ";}\n"


def fp_pressure(n):
    expr = "fp_leaf(x)"
    for i in range(n,0,-1):
        expr = f"(x+{i}.0)+({expr})"
    return "double fp(double x){return "+expr+";}\n"


source = (
    "int leaf(int);double fp_leaf(double);\n"
    + "".join(hot_cold(n) for n in (10,14,20))
    + frequent(16) + fp_pressure(15)
    + """
int multi(int x,int n){
 int hot=x+1, r=0;
 for(int i=0;i<n;i++){
  if(i%2){r+=leaf(hot);continue;}
  r+=hot;
 }
 return r;
}
int irreducible(int n){
 int a=0;
 if(n%2)goto second;
 first: a+=2; if(--n<=0)return a;
 second: a+=3; if(--n>0)goto first;
 return a;
}
int main(void){
"""
    + "".join(f"if(hot{n}(3,4)!={expected(n,3,4)})return {k+1};\n"
              for k,n in enumerate((10,14,20)))
    + f"if(frequent(3)!={10*(3+2+1)+sum(3+i+10 for i in range(16))})return 4;\n"
    + f"if(fp(3.0)!={15*3+sum(range(1,16))+5}.0)return 5;\n"
    + "if(multi(3,6)!=27 || irreducible(4)!=10 || irreducible(3)!=8)return 6;\n"
      "return 42;}\n"
)
peer = "int leaf(int x){return x+1;}\ndouble fp_leaf(double x){return x+2.0;}\n"


def run(*args):
    p = subprocess.run([tool,*args],cwd=work,capture_output=True,timeout=120)
    if p.returncode:
        raise RuntimeError((args,p.returncode,p.stdout,p.stderr))
    return p.stdout.decode(errors="replace")


def execute(label):
    if runner or os.name=="nt":
        rc=subprocess.run(([runner] if runner else [])+[work/"app.exe"],cwd=work,timeout=45).returncode
        assert rc==42,(label,rc)


def report(output):
    return {n.lstrip("$"):(int(candidates),int(spills),int(cost),int(depth))
            for n,candidates,spills,cost,depth in re.findall(
                r"regalloc (\S+) global candidates=(\d+) spills=(\d+) cost=(\d+) depth=(\d+)",output)}


with tempfile.TemporaryDirectory() as d:
    work=Path(d)
    (work/"case.c").write_text(source,encoding="ascii")
    (work/"peer.c").write_text(peer,encoding="ascii")
    run("cc","-O2","-c","peer.c","-o","peer.o")
    results={}
    for mode in ("-fno-spill-cost","-fspill-cost"):
        output=run("cc","-O2",mode,"-fregalloc-report","-c","case.c","-o","case.o")
        results[mode]=report(output)
        print(mode, "text bytes",struct.unpack_from("<I",(work/"case.o").read_bytes(),36)[0])
        for name in ("hot10","hot14","hot20","frequent","fp"):
            print(name,results[mode][name])
        run("link","case.o","peer.o","-o","app.exe")
        execute(mode)
        inspect(work/"app.exe")
    a,b=(results[m] for m in ("-fno-spill-cost","-fspill-cost"))
    for name in a.keys() & b.keys():
        assert a[name][0]==b[name][0],name
        assert b[name][2]<=a[name][2],(name,a[name],b[name])
    for name in ("hot10","hot14","hot20"):
        assert a[name][3]==b[name][3]==2 and a[name][1]>0
        assert b[name][2]<a[name][2],(name,a[name],b[name])
    assert a["frequent"][3]==b["frequent"][3]==0
    assert b["frequent"][2]<a["frequent"][2],(a["frequent"],b["frequent"])
    assert a["multi"][3]==b["multi"][3]==1
    assert a["irreducible"][3]==b["irreducible"][3]==0
    # Check default and explicit options through serialized IR.
    run("cfront","-O2","case.c","-o","case.ir")
    old=report(run("genobj","-O2","-fno-spill-cost","-fregalloc-report","case.ir","-o","case.o"))
    staged=report(run("genobj","-O2","-fregalloc-report","case.ir","-o","case.o"))
    # IR serialization and reoptimization may change candidate counts.
    for name in ("hot10","hot14","hot20","frequent","fp"):
        assert staged[name][2]<=old[name][2],(name,staged[name],old[name])
    for name in ("hot10","hot14","hot20"):
        assert staged[name][2]<old[name][2] and staged[name][3]==2
    run("archive","-o","libpeer.a","peer.o")
    run("link","--gc-sections","case.o","libpeer.a","-o","app.exe")
    execute("IR and archive")
    # Direct PE generation, with default cost mode.
    run("cc","-O2","case.c","peer.c","-o","app.exe")
    execute("direct PE")
print("Cost-based register coloring, loop weights and spill regression OK")
