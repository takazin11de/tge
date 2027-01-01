"""Check C23 math return values, representations, generic selection and linking."""
from pathlib import Path
import os,subprocess,tempfile
from verify_ucrt import check

root=Path(__file__).resolve().parents[1]
runner=[os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
src=root/'tests/math_functions.c'
def build(*args):
    subprocess.run(runner+[str(root/'tge.exe'),*args],cwd=work,check=True,timeout=90)
def run(label):
    check(work/'math.exe')
    rc=subprocess.run(runner+[str(work/'math.exe')],cwd=work,timeout=30).returncode
    if rc!=42:
        line=next((s.strip() for s in src.read_text().splitlines() if f'return {rc};' in s),'unexpected exit')
        raise RuntimeError(f'{label}: {rc} {line}')
    print('C23 math',label,'OK',flush=True)
with tempfile.TemporaryDirectory() as tmp:
    work=Path(tmp)
    for mode,level in [('-ffreestanding','-O0'),('-fhosted','-O2')]:
        build('cc',mode,level,str(src),'-o','math.exe')
        run(mode+' '+level)
    build('cc','-fhosted','-c',str(src),'-o','math.o')
    build('link','math.o','-o','math.exe')
    run('COFF automatic runtime')
