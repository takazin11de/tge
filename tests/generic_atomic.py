"""Generic atomic operations in native and staged builds, including linkage checks."""
import os
from pathlib import Path
import subprocess
import tempfile
from verify_ucrt import check

root = Path(__file__).resolve().parents[1]
runner = [os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
main = str(root/'tests/generic_atomic.c')
peer = str(root/'tests/generic_atomic_peer.c')

def build(*args, reject=False):
    result = subprocess.run(runner+[str(root/'tge.exe'),*args], cwd=work,
                            timeout=60, check=not reject)
    if reject and result.returncode != 1:
        raise RuntimeError(f'expected diagnostic for {args}: {result.returncode}')

def run(label, standalone=True, *, threads=False):
    exe = work/'atomic.exe'
    imports = check(exe, allow_kernel32=threads)
    if standalone and imports:
        raise RuntimeError(f'unexpected imports: {imports}')
    rc = subprocess.run(runner+[str(exe)], cwd=work, timeout=30).returncode
    if rc != 42:
        raise RuntimeError(f'{label}: exit {rc}')
    print('atomic', label, 'OK', flush=True)

with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    for mode, opt in [('-ffreestanding','-O0'),('-fhosted','-O2')]:
        build('cc',mode,opt,main,peer,'-o','atomic.exe')
        run(mode+' '+opt, mode=='-ffreestanding')
    for src,name in [(main,'main'),(peer,'peer')]:
        build('cc','-ffreestanding','-O2','-c',src,'-o',name+'.o')
        build('cprep',src,'-o',name+'.i')
        build('cfront',name+'.i','-o',name+'.ir')
        build('genobj','-O2',name+'.ir','-o',name+'-ir.o')
    build('link','peer.o','main.o','-o','atomic.exe')
    run('COFF')
    build('archive','-o','libpeer.a','peer-ir.o')
    build('link','main-ir.o','libpeer.a','-o','atomic.exe')
    run('preprocessed IR and archive')

    build('cc','-O2','-fhosted',str(root/'tests/generic_atomic_threads.c'),'-o','atomic.exe')
    run('concurrent compare-exchange',False,threads=True)
    for expr in ['atomic_compare_exchange_strong(&a,&i,v)',
                 'atomic_store(&c,v)', 'atomic_load_explicit(&a,memory_order_release)',
                 'atomic_fetch_add(&a,v)', 'atomic_store(&a,i)']:
        (work/'bad.c').write_text('#include <stdatomic.h>\n'
            'typedef struct {long long x,y;} P; void f(void){'
            '_Atomic(P) a; const _Atomic(P) c; int i; P v;'+expr+';}')
        build('cc','-fsyntax-only','bad.c',reject=True)
