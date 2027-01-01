"""C23 public signatures, linkage across units, and assertion diagnostics."""
from pathlib import Path
import os
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
runner = [os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
main = str(root/'tests/standard_library.c')
peer = str(root/'tests/standard_library_peer.c')
diagnostic = root/'tests/assertions.c'

def build(*args, reject=False):
    r = subprocess.run(runner+[str(root/'tge.exe'), *args], cwd=work,
                       timeout=90, check=not reject)
    if reject and r.returncode != 1:
        raise RuntimeError(f'expected diagnostic: {args}, exit {r.returncode}')

def run(label):
    r = subprocess.run(runner+[str(work/'lib.exe')], cwd=work,
                       capture_output=True, timeout=30)
    if r.returncode != 42:
        raise RuntimeError(f'{label}: exit {r.returncode}, stderr={r.stderr!r}')
    print(label,'OK',flush=True)
    return r.stderr

with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    for mode,opt in [('-ffreestanding','-O0'),('-fhosted','-O2')]:
        build('cc',mode,opt,main,peer,'-o','lib.exe')
        run('C23 library '+mode+' '+opt)
    build('cfront','-fhosted',main,'-o','main.ir')
    build('genobj','-O2','main.ir','-o','main.o')
    build('cc','-fhosted','-c',peer,'-o','peer.o')
    build('link','main.o','peer.o','-o','lib.exe')
    run('C23 library split IR')
    build('cc','-fhosted','-O2',str(diagnostic),'-o','lib.exe')
    msg = run('assert and NDEBUG')
    line = next(i for i,s in enumerate(diagnostic.read_text().splitlines(),1)
                if 'assert(x == 42)' in s)
    for token in (f'assertions.c({line})'.encode(),b'check_value',b'x == 42'):
        if token not in msg:
            raise RuntimeError(f'missing {token!r} in stderr: {msg!r}')
    for bad in ['double (*f)(double)=sinl;', 'double x;modfl(1.L,&x);',
                'double (*f)(const char*,char**)=strtold;']:
        (work/'bad.c').write_text('#include <math.h>\n#include <stdlib.h>\nvoid test(void){'+bad+'}')
        build('cc','-fsyntax-only','bad.c',reject=True)
