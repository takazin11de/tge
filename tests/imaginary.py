"""Exercise imaginary types and Annex G cases on Windows x64."""
from pathlib import Path
import os
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
runner = [os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []

def build(*args):
    subprocess.run(runner + [str(root/'tge.exe'), *args], cwd=work,
                   check=True, timeout=90)

def run(label):
    rc = subprocess.run(runner + [str(work/'check.exe')], cwd=work, timeout=30).returncode
    if rc != 42:
        raise RuntimeError(f'{label}: exit {rc}')
    print(label, 'OK', flush=True)

with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    for names in [('imaginary', 'imaginary_peer'), ('complex_special',), ('complex_rounding',)]:
        paths = [str(root/'tests'/(name+'.c')) for name in names]
        for mode, opt in [('-ffreestanding', '-O0'), ('-fhosted', '-O2')]:
            build('cc', mode, opt, *paths, '-o', 'check.exe')
            run(names[0]+' '+mode+' '+opt)
        for name, src in zip(names, paths):
            build('cfront', '-fhosted', src, '-o', name+'.ir')
            build('genobj', '-O2', name+'.ir', '-o', name+'.o')
        build('link', *[name+'.o' for name in names], '-o', 'check.exe')
        run(names[0]+' split IR')
