"""Test the runtime as installed, using both implicit and explicit linking."""
from pathlib import Path
import os
import re
import subprocess
import tempfile
from verify_ucrt import check

root = Path(__file__).resolve().parents[1]
tool = root / 'tge.exe'
src = root / 'tests/generic_library.c'
archive = root / 'lib/libtgecrt.a'
runner = [os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
checks = {}
for line_no, line in enumerate(src.read_text().splitlines(), 1):
    match = re.search(r'return (\d+);', line)
    if match:
        checks[int(match[1])] = f'{src.name}:{line_no} {line.strip()}'

def build(*args):
    subprocess.run(runner + [str(tool), *args], cwd=work, check=True, timeout=90)

def run(label):
    print('Checking',label,flush=True)
    imports = check(work/'app.exe')
    if any(name == 'mbsinit' for lib,name in imports):
        raise RuntimeError(f'{label}: mbsinit must not be imported')
    code = subprocess.run(runner + [str(work/'app.exe')], cwd=work, timeout=30).returncode
    if code != 42:
        raise RuntimeError(f'{label}: exit {code} (0x{code & 0xffffffff:08x}), '
                           + checks.get(code, 'unexpected exit'))
    print(label, 'OK', flush=True)

with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    if not archive.read_bytes().startswith(b'!<arch>\n'):
        raise RuntimeError('Invalid libtgecrt.a')
    for mode, level in [('-ffreestanding','-O0'),('-fhosted','-O2')]:
        build('cc', mode, level, str(src), '-o', 'app.exe')
        run('generic_library '+mode+' '+level)
    build('cc', '-fhosted', '-c', str(src), '-o', 'full.o')
    build('link', 'full.o', '-o', 'app.exe')
    run('COFF automatic runtime')
    (work/'signed.c').write_text("""#include <inttypes.h>
#ifdef strtomax
#error invalid alias
#endif
#ifdef wcstomax
#error invalid wide alias
#endif
int narrow(void){char*end;return strtoimax("-0b101010!",&end,0)==-42 && *end=='!';}
""",encoding='ascii')
    (work/'wide.c').write_text("""#include <inttypes.h>
int narrow(void);
int main(void){
 unsigned short*end;
 return narrow() && wcstoimax(L"+0B101010?", &end, 2)==42 && *end=='?' ? 42:40;
}
""",encoding='ascii')
    build('cc','-c','signed.c','-o','signed.o')
    build('cfront','wide.c','-o','wide.ir')
    build('genobj','wide.ir','-o','wide.o')
    build('link','signed.o','wide.o','-o','app.exe')
    run('intmax binary conversions across translation units')
    image=(work/'app.exe').read_bytes()
    for symbol in (b'_gmtime64_s\0',b'mbrtoc32\0',b'nextafterf\0'):
        if symbol in image:
            raise RuntimeError('unused runtime member imported '+repr(symbol))
    (work/'explicit.c').write_text('double roundeven(double); int main(void){return roundeven(42.5)==42.0?42:41;}', encoding='ascii')
    build('cc','-c','explicit.c','-o','explicit.o')
    build('link','explicit.o','-ltgecrt','-o','app.exe')
    run('explicit -ltgecrt and transitive UCRT imports')
