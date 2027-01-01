"""Check the optimized IR as well as direct, serialized and linked results."""
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

tool = Path(sys.argv[1] if len(sys.argv)>1 else "tge.exe").resolve()
runner = os.getenv("TGE_RUNNER")
source = """
int calls;
int touch(void){calls++;return 15;}
int overwritten(int a){int x=a*100;x=42;return x;}
int merge(int a){int x;if(a)x=32;else x=10;return x;}
int sparse(int a){int x=5;if(x-5)return touch();return a+2;}
int control(int a){int y;if(a)y=a*17;else y=a+55;return 42;}
int effects(void){volatile int x=0;x=7;x=touch();return x;}
int change(int *x){*x=42;return 0;}
int escaped(void){int a=1;change(&a);return a;}
int flow(int n){
 int x=1;
 while(n>0){if(n%2)x+=n;else x*=2;n--;}
 return x;
}
int overwritten_paths(int a){
 int y=111;if(a)y=20;else y=30;return y;
}
int guarded(int a){int x=7;if(a)x=21;return x;}
int ternary(int x){int flag=1;return flag ? x+1 : touch();}
int main(void){
 if(overwritten(31)!=42 || merge(0)+merge(1)!=42)return 1;
 if(sparse(40)!=42||control(2)!=42||calls)return 2;
 if(effects()!=15||calls!=1||escaped()!=42)return 3;
 if(flow(4)!=11||flow(0)!=1)return 4;
 if(overwritten_paths(0)!=30||overwritten_paths(1)!=20)return 5;
 if(guarded(0)!=7||guarded(1)!=21)return 6;
 if(ternary(41)!=42||calls!=1)return 7;
 return 42;
}
"""


def run(*args):
    p = subprocess.run([tool,*args],cwd=work,capture_output=True,timeout=90)
    if p.returncode:
        raise RuntimeError((args,p.returncode,p.stdout,p.stderr))
    return p.stdout.decode("utf-8","replace")


def execute():
    if os.name=="nt" or runner:
        p=subprocess.run(([runner] if runner else [])+[work/"app.exe"],cwd=work,timeout=30)
        if p.returncode!=42:
            raise RuntimeError(("SSA result",p.returncode))


with tempfile.TemporaryDirectory() as d:
    work=Path(d)
    (work/"case.c").write_text(source,encoding="ascii")
    for level in ("-O0","-O2"):
        ir=run("cc",level,"-ir","case.c","-o","app.exe")
        execute()
    blocks=dict(re.findall(r"(?m)^(\w+):\r?\n((?: [^\n]*\n)*)",ir))
    for name in ("overwritten","merge","control","sparse"):
        assert " = load " not in blocks[name] and " = store " not in blocks[name],blocks[name]
    assert " = phi " in blocks["merge"]
    assert "[42]" in blocks["overwritten"] and " = * " not in blocks["overwritten"]
    assert " = jz " not in blocks["control"] and " = jz " not in blocks["sparse"]
    assert " = touch " not in blocks["sparse"] and " = touch " not in blocks["ternary"]
    assert "[111]" not in blocks["overwritten_paths"]
    assert blocks["effects"].count(" = store ")>=3 and " = load " in blocks["effects"]
    for level in ("-O0","-O2"):
        run("cfront",level,"case.c","-o","case.ir")
        run("genobj","-O2","case.ir","-o","case.o")
        run("link","--gc-sections","case.o","-o","app.exe")
        execute()
print("SSA promotion, conditional propagation, DCE, DSE and control flow OK")
