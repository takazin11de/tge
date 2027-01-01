"""TGE public commands. Invoke from the repository root after building tge.exe."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess
import struct
import json
import os

root=Path(__file__).resolve().parents[1]
tool=root/'tge.exe'

def run(*args,bad=False):
    r=subprocess.run([tool,*args],cwd=wd,capture_output=True,timeout=60)
    if r.returncode!=int(bad):
        raise RuntimeError((args,r.returncode,r.stdout,r.stderr))
    return r.stdout

def execute(name):
    r=subprocess.run([wd/name],cwd=wd,capture_output=True,timeout=30)
    if r.returncode!=42:
        raise RuntimeError((name,r.returncode,r.stdout,r.stderr))

with TemporaryDirectory() as d:
    wd=Path(d)
    if b'Tiny Generator for Executables' not in run('--version'):raise RuntimeError('product name')
    help_text=run('--help')
    for command in 'cc cprep cfront genobj link windres gendef imports def2lib archive strip'.split():
        if ('tge '+command+' ').encode() not in help_text:raise RuntimeError(command)
    run('unknown-command','--help',bad=True)
    (wd/'config.h').write_text('#define BASE 21\n')
    (wd/'demo.c').write_text('''#include "config.h"
#include <stdio.h>
extern int twice(int);
static int number = BASE;
int *ptr = &number;
int (*fn)(int) = twice;
int main(void) {
    puts("TGE");
    return *ptr > 0 ? fn(*ptr) : 1;
}
''')
    (wd/'twice.c').write_text('int twice(int n){return n+n;}')
    run('demo.c','twice.c','-o','implicit.exe',bad=True)
    run('cc','demo.c','twice.c','-o','all.exe')
    execute('all.exe')
    run('cprep','demo.c','-o','demo.i')
    (wd/'demo.c').unlink()
    (wd/'config.h').unlink()
    run('cfront','demo.i','-o','demo.ir')
    (wd/'demo.i').unlink()
    if (wd/'demo.ir').read_bytes()[:8]!=b'TGEIR001':raise RuntimeError('IR header')
    run('genobj','demo.ir','-o','demo.o')
    run('cfront','twice.c')
    run('genobj','twice.ir')
    run('archive','-o','libtwice.a','twice.o')
    (wd/'twice.o').unlink()
    (wd/'payload.bin').write_bytes(b'TGE_RESOURCE_PAYLOAD')
    (wd/'data.rc').write_text('101 RCDATA "payload.bin"\n')
    run('windres','data.rc','-o','data.res')
    (wd/'payload.bin').unlink()
    (wd/'data.rc').unlink()
    run('link','demo.o','libtwice.a','data.res','-o','demo.exe')
    if b'TGE_RESOURCE_PAYLOAD' not in (wd/'demo.exe').read_bytes():raise RuntimeError('resource')
    execute('demo.exe')
    run('imports','demo.exe','--json','-o','imports.json')
    json.loads((wd/'imports.json').read_text())
    run('strip','demo.exe','-o','small.exe')
    execute('small.exe')
    if (wd/'small.exe').stat().st_size>=(wd/'demo.exe').stat().st_size:raise RuntimeError('strip')
    run('gendef',str(Path(os.environ['SystemRoot'])/'System32/kernel32.dll'),'-o','test.def')
    run('def2lib','test.def','-o','kernel.a')
    if not (wd/'kernel.a').read_bytes().startswith(b'!<arch>\n'):raise RuntimeError('import library')
    (wd/'bad.ir').write_bytes((wd/'demo.ir').read_bytes()[:-1])
    run('genobj','bad.ir',bad=True)
    (wd/'bad.res').write_bytes(struct.pack('<II',1,32))
    run('link','demo.o','libtwice.a','bad.res',bad=True)
    for source in ['type_layout.c','conversions.c']:
        run('cfront',root/'tests'/source,'-o','extra.ir')
        run('genobj','extra.ir','-o','extra.o')
        run('link','extra.o','-o','extra.exe')
        if source=='type_layout.c':execute('extra.exe')
print('TGE commands, independent IR stages, resources and PE tools OK')
