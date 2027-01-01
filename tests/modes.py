"""Exercise the frontend without a linker, then both Win64 startup policies."""
from pathlib import Path
import os, subprocess, sys, tempfile

cc = sys.argv[1:] or [str(Path('tge.exe').resolve())]
runner = [os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
with tempfile.TemporaryDirectory() as folder:
    src = Path(folder)/'mode.c'
    exe = src.with_suffix('.exe')
    def compile_case(source, *flags, expected=0):
        if exe.exists():
            exe.unlink()
        src.write_text(source, encoding='ascii')
        p = subprocess.run(cc+['cc']+list(flags)+[str(src),'-o',str(exe)],capture_output=True,timeout=30)
        if p.returncode != expected:
            raise RuntimeError((flags,p.returncode,p.stdout,p.stderr))
        if exe.exists() != (not expected and '-fsyntax-only' not in flags):
            raise RuntimeError(('unexpected output state',flags))
    def execute(*args):
        if os.name=='nt' or runner:
            result=subprocess.run(runner+[str(exe),*args],timeout=15)
            if result.returncode!=42:
                raise RuntimeError(('exit status',result.returncode))

    compile_case('extern int f(void); int g(void){return f();}', '-fsyntax-only','-lmissing')
    compile_case('int g(void){return undeclared;}', '-fsyntax-only',expected=1)
    for flags in [(),('-fhosted','-ffreestanding')]:
        compile_case('static_assert(!__STDC_HOSTED__); int main(void){return 42;}',*flags)
        if b'ucrtbase.dll' in exe.read_bytes().lower():
            raise RuntimeError('unexpected UCRT dependency')
        execute()
    compile_case('static_assert(__STDC_HOSTED__==1); int main(void){return 42;}',
                 '-ffreestanding','-fhosted')
    data=exe.read_bytes()
    for name in (b'ucrtbase.dll',b'_configure_narrow_argv',b'exit\0'):
        if name not in data:
            raise RuntimeError(('missing hosted import',name))
    execute()
    compile_case('unsigned long long strlen(const char*); int main(void){return 39+strlen("abc");}', '-fhosted')
    execute()
    compile_case('#include <string.h>\nint main(int n,char **v){return n==2 && !v[n] && !strcmp(v[1],"hello world") ? 42:1;}', '-fhosted')
    execute('hello world')
print('Frontend and startup modes OK' if os.name=='nt' or runner else 'Frontend and PE checks OK (runtime skipped)')
