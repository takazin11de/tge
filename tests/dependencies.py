"""Makefile dependency regression checks. Run from the TGE root."""
from pathlib import Path
import os,shutil,subprocess,sys,tempfile

cc=Path(sys.argv[1] if len(sys.argv)>1 else 'tge.exe').resolve()
def run(*args,ok=True):
    p=subprocess.run([str(cc),'cc',*args],cwd=work,capture_output=True,timeout=30)
    if p.returncode != (0 if ok else 1):
        raise RuntimeError((args,p.returncode,p.stdout,p.stderr))
    return p.stdout.replace(b'\r\n',b'\n').decode('ascii')

def flat(s):
    return ' '.join(s.replace('\\\n',' ').split())

with tempfile.TemporaryDirectory() as d:
    work=Path(d)
    def put(path,s):
        (work/path).write_text(s,encoding='ascii')
    (work/'inc').mkdir()
    (work/'bin').mkdir()
    put('app.c','''#include <stddef.h>
#define HEADER "top.h"
#include HEADER
#include "top.h"
#if 0
#include "never.h"
#endif
#if __has_include("probe.h")
#define EXTRA 1
#endif
unsigned char data[]={
#embed "data.bin"
};
int f(void);
int main(void){return f()+data[0];}
''')
    put('top.h','#pragma once\n#include <leaf.h>\n')
    put('inc/leaf.h','#pragma once\n#define VALUE 40\n')
    put('other.c','#include <leaf.h>\nint f(void){return VALUE;}\n')
    put('probe.h','')
    (work/'data.bin').write_bytes(bytes([2]))
    opts=['-Iinc','app.c','other.c']
    a=run('-MM',*opts)
    assert flat(a)=='app.o: app.c top.h inc/leaf.h data.bin other.o: other.c inc/leaf.h',a
    assert not (work/'a.exe').exists()
    run(*opts,'-MD','-MP','-o','bin/test.exe')
    dep=work/'bin/test.d'
    s=dep.read_text()
    assert s.startswith('bin/test.exe: app.c') and 'include/stddef.h' in s and 'never.h' not in s and 'probe.h' not in s,s
    assert s.count('top.h')==2 and 'other.c:' not in s and 'data.bin:' in s
    run('-MMD','-MP','-o','bin/test.exe',*opts)
    s=dep.read_text()
    assert flat(s)=='bin/test.exe: app.c top.h inc/leaf.h data.bin other.c top.h: inc/leaf.h: data.bin:',s
    run('-MMD','-MFcustom.d','-MT','raw','-MQbin/t #$.exe',*opts)
    assert (work/'custom.d').read_text().startswith(r'raw bin/t\ \#$$.exe:'), 'quoting'
    assert (work/'a.exe').exists()
    put('gen.c','#include "later.h"\n')
    run('-MG','-MM','-MF','gen.d','gen.c')
    assert (work/'gen.d').read_text()=='gen.o: gen.c later.h\n'
    run('-MG','-MD','gen.c',ok=False)
    run('-MM','-MF','gen.d','gen.c',ok=False)
    assert (work/'gen.d').read_text()=='gen.o: gen.c later.h\n'
    run('-M','-I','inc','-MF','-','app.c')
    run('-M','-I','inc','-o','only.d','app.c')
    assert 'include/stddef.h' in (work/'only.d').read_text()
    run('-MM','-Iinc','app.c','-MF','./app.c',ok=False)
    run('-MMD','-MF','bad.exe','-o','bad.exe',*opts,ok=False)
    put('fail.c','int main(void){return ;\n')
    run('-MMD','-o','broken.exe','fail.c',ok=False)
    assert not (work/'broken.d').exists()
    put('cash #$.h','#define X 42\n')
    put('space.c','#include "cash #$.h"\nint main(void){return X;}\n')
    run('-MMD','-MP','-o','bin/space app.exe','space.c')
    assert r'cash\ \#$$.h' in (work/'bin/space app.d').read_text()
    make=shutil.which('mingw32-make') or shutil.which('make')
    if make:
        put('Makefile','-include bin/test.d\n-include bin/space\\ app.d\nbin/test.exe bin/space\\ app.exe:\n\t@echo rebuild\n')
        import time
        old=time.time()-30
        for f in work.rglob('*'):
            if f.is_file():os.utime(f,(old,old))
        def query(target,want):
            p=subprocess.run([make,'-q',target],cwd=work,timeout=20,env=dict(os.environ,TMPDIR=str(work)))
            assert p.returncode==want,(target,p.returncode,want)
        for target,leaf in [('bin/test.exe','inc/leaf.h'),('bin/space app.exe','cash #$.h')]:
            query(target,0)
            newer=(work/target).stat().st_mtime+3
            os.utime(work/leaf,(newer,newer))
            query(target,1)
            (work/leaf).unlink()
            query(target,1)
        print('GNU Make dependency checks OK')
    print('TGE dependency output OK')
