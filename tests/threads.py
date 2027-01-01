"""Run real Win64 threads, with a timeout so failures do not hang verify."""
from pathlib import Path
import os,subprocess,tempfile

root=Path(__file__).resolve().parents[1]
runner=[os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
def build(*args):
    subprocess.run(runner+[str(root/'tge.exe'),*args],cwd=work,check=True,timeout=60)
def run(label):
    try:
        rc=subprocess.run(runner+[str(work/'threads.exe')],cwd=work,timeout=30).returncode
    except subprocess.TimeoutExpired:
        raise RuntimeError(label+' timed out after 30 seconds') from None
    if rc!=42:raise RuntimeError(f'{label}: exit {rc} (0x{rc&0xffffffff:08x})')
    print(label,'OK',flush=True)

with tempfile.TemporaryDirectory() as tmp:
    work=Path(tmp)
    src=str(root/'tests/threads.c')
    for mode,opt in [('-ffreestanding','-O0'),('-fhosted','-O2')]:
        build('cc',mode,opt,src,'-o','threads.exe')
        image=(work/'threads.exe').read_bytes().lower()
        for name in [b'_beginthreadex',b'_endthreadex',b'sleepconditionvariablesrw']:
            if name+b'\0' not in image:raise RuntimeError(('missing thread import',name))
        if b'vcruntime140_threads' in image:raise RuntimeError('unexpected runtime DLL')
        run(mode+' '+opt)
    build('cc','-fhosted','-c',src,'-o','threads.o')
    build('link','threads.o','-o','threads.exe')
    run('COFF automatic thread runtime')
    build('cc','-fhosted',str(root/'examples/threads.c'),'-o','threads.exe')
    output=subprocess.check_output(runner+[str(work/'threads.exe')],cwd=work,timeout=30)
    if output.strip()!=b'42':raise RuntimeError(('thread example',output))
    (work/'tls.c').write_text("""#include <threads.h>
static thread_local int local=7;
static int child(void*p){if(local!=7)return 1;local=42;return local;}
int main(void){
 thrd_t t;int r=0;local=9;
 if(thrd_create(&t,child,0)||thrd_join(t,&r))return 2;
 return local==9?r:3;
}
""")
    build('cc','-fhosted','tls.c','-o','threads.exe')
    run('thread_local isolation')
