"""Nonlocal jumps in native and staged builds, including linkage checks."""
import os
from pathlib import Path
import subprocess
import tempfile
from verify_ucrt import check

root = Path(__file__).resolve().parents[1]
runner = [os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
main = str(root/'tests/nonlocal_jump.c')
peer = str(root/'tests/nonlocal_jump_peer.c')

def build(*args, reject=False):
    result = subprocess.run(runner+[str(root/'tge.exe'),*args], cwd=work,
                            timeout=60, check=not reject)
    if reject and result.returncode != 1:
        raise RuntimeError(f'expected diagnostic for {args}: {result.returncode}')

def run(label, standalone=True):
    exe = work/'jump.exe'
    imports = check(exe)
    if standalone and imports:
        raise RuntimeError(f'unexpected imports: {imports}')
    for dll, name in imports:
        if any(s in name.lower() for s in ('setjmp','longjmp','rtlunwind','raiseexception','rtlrestorecontext')):
            raise RuntimeError(f'external nonlocal jump dependency: {dll}!{name}')
    rc = subprocess.run(runner+[str(exe)], cwd=work, timeout=30).returncode
    if rc != 42:
        raise RuntimeError(f'{label}: exit {rc}')
    print('setjmp', label, 'OK', flush=True)

with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    for mode, opt in [('-ffreestanding','-O0'),('-fhosted','-O2')]:
        build('cc',mode,opt,main,peer,'-o','jump.exe')
        run(mode+' '+opt, mode=='-ffreestanding')
    for src,name in [(main,'main'),(peer,'peer')]:
        build('cc','-ffreestanding','-O2','-c',src,'-o',name+'.o')
        build('cprep',src,'-o',name+'.i')
        build('cfront',name+'.i','-o',name+'.ir')
        build('genobj','-O2',name+'.ir','-o',name+'-ir.o')
    build('link','peer.o','main.o','-o','jump.exe')
    run('COFF')
    build('archive','-o','libpeer.a','peer-ir.o')
    build('link','main-ir.o','libpeer.a','-o','jump.exe')
    run('preprocessed IR and archive')
    build('cc','-O2','-ffreestanding',str(root/'tests/nonlocal_jump_env.c'),'-o','jump.exe')
    run('floating environment',False)
    for expr in ['setjmp(&i)', 'setjmp(env, 1)', 'longjmp(env)', 'longjmp(&i,1)']:
        (work/'bad.c').write_text('#include <setjmp.h>\nvoid f(void){jmp_buf env;int i;'+expr+';}')
        build('cc','-fsyntax-only','bad.c',reject=True)
