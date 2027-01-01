"""Complex ABI, static TLS relocation, IR round trip and archive extraction."""
from pathlib import Path
import os
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
runner = [os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
main = str(root/'tests/complex_math.c')
peer = str(root/'tests/complex_math_peer.c')

def build(*args, reject=False):
    cmd = runner + [str(root/'tge.exe'), *args]
    result = subprocess.run(cmd, cwd=work, timeout=60, check=not reject)
    if reject and result.returncode != 1:
        raise RuntimeError(f'expected diagnostic for {args}, got {result.returncode}')

def run(label):
    code = subprocess.run(runner+[str(work/'app.exe')], cwd=work, timeout=30).returncode
    if code != 42:
        raise RuntimeError(f'{label}: exit {code}')
    print(label, 'OK', flush=True)

with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    build('cc', '-fhosted', main, peer, '-o', 'app.exe')
    run('complex and TLS direct')
    for name, src in [('main', main), ('peer', peer)]:
        build('cc', '-O2', '-fhosted', '-c', src, '-o', name+'.o')
        build('cfront', '-fhosted', src, '-o', name+'.ir')
        build('genobj', '-O2', name+'.ir', '-o', name+'-ir.o')
    build('link', 'peer.o', 'main.o', '-o', 'app.exe')
    run('complex and TLS COFF')
    build('archive', '-o', 'libpeer.a', 'peer-ir.o')
    build('link', 'main-ir.o', 'libpeer.a', '-o', 'app.exe')
    run('complex and TLS IR archive')
    build('cc', '-fhosted', main, 'peer.o', '-o', 'app.exe')
    run('complex and TLS mixed input')
    for expr in ['z<z', 'z%2', 'z&z']:
        (work/'bad.c').write_text('int f(double _Complex z){return '+expr+';}')
        build('cc', '-fsyntax-only', 'bad.c', reject=True)
    (work/'missing.c').write_text('extern thread_local int absent; int main(void){return absent;}')
    build('cc', '-c', 'missing.c', '-o', 'missing.o')
    build('link', 'missing.o', '-o', 'missing.exe', reject=True)
