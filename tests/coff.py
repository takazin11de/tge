"""Regression tests for AMD64 object files. Run from the TGE directory."""
import os, subprocess, sys, tempfile, struct
from pathlib import Path
cc=sys.argv[1:] or [str(Path('tge.exe').resolve())]
runner=[os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
def invoke(*args,bad=False):
    r=subprocess.run(cc+['cc']+list(args),capture_output=True,timeout=45)
    if r.returncode != int(bad):
        raise RuntimeError((args,r.returncode,r.stdout,r.stderr))
def execute():
    if runner or os.name=='nt':
        r=subprocess.run(runner+['./test.exe'],timeout=20)
        if r.returncode!=42:
            raise RuntimeError(('result',r.returncode))
with tempfile.TemporaryDirectory() as tmp:
    old=os.getcwd()
    cc=[str(Path(x).resolve()) if Path(x).is_file() else x for x in cc]
    runner=[str(Path(x).resolve()) for x in runner]
    os.chdir(tmp)
    try:
        Path('a.c').write_text('''extern int numbers[];
int *second=numbers+1;
int external_function(int);
int (*callback)(int)=external_function;
static int local(void){return 2;}
int main(void){return callback(*second)+local();}
''')
        Path('b.c').write_text('''extern int shared;
static int local(void){return 3;}
int external_function(int n){return local()+n+shared;}
''')
        Path('data.c').write_text('int numbers[]={10,30}; int shared=7;')
        invoke('-c','-MMD','a.c')
        if 'a.o:' not in Path('a.d').read_text(): raise RuntimeError('dependency target')
        invoke('-c','b.c','-o','b.obj')
        invoke('-c','data.c')
        buf=Path('a.o').read_bytes()
        machine,count=struct.unpack_from('<HH',buf)
        if machine!=0x8664 or count<4: raise RuntimeError('machine')
        sections={buf[20+40*i:28+40*i].rstrip(b'\0') for i in range(count)}
        if not {b'.text',b'.data',b'.pdata',b'.xdata'}<=sections: raise RuntimeError(sections)
        invoke('a.o','b.obj','data.o','-o','test.exe')
        execute()
        invoke('data.o','a.c','b.obj','-o','test.exe')
        execute()
        invoke('a.o','data.c','b.obj','-o','test.exe')
        execute()
        invoke('a.o','b.obj',bad=True)
        invoke('a.o','b.obj','data.o','data.o',bad=True)
        invoke('a.o','b.obj','data.o','b.obj',bad=True)
        Path('bad.o').write_bytes(buf[:-1])
        invoke('bad.o',bad=True)
        Path('host.c').write_text('#include <string.h>\nint main(int n,char**v){return n==1 && v[0] && strlen(v[0]) ? 42:1;}')
        invoke('-fhosted','-c','host.c')
        Path('host.c').unlink()
        invoke('host.o','-o','test.exe')
        execute()
    finally:
        os.chdir(old)
print('AMD64 COFF, separate compilation and mixed linking OK')
