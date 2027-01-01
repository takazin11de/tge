"""Verify dynamic rounding, sticky flags and the independent IR path."""
from pathlib import Path
import os,subprocess,tempfile
from verify_ucrt import check
root=Path(__file__).resolve().parents[1]
runner=[os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
src=root/'tests/floating_environment.c'
def build(*args):
    subprocess.run(runner+[str(root/'tge.exe'),*args],cwd=work,check=True,timeout=90)
def run(label):
    imports=check(work/'fp.exe')
    if any(name in ('fegetround','feraiseexcept','fegetenv','feupdateenv') for dll,name in imports):
        raise RuntimeError('unexpected UCRT fenv fallback')
    rc=subprocess.run(runner+[str(work/'fp.exe')],cwd=work,timeout=30).returncode
    if rc!=42:
        line=next((s.strip() for s in src.read_text().splitlines() if f'return {rc};' in s),'unexpected exit')
        raise RuntimeError(f'{label}: {rc} {line}')
    print('Floating environment and single rounding',label,'OK',flush=True)
with tempfile.TemporaryDirectory() as tmp:
    work=Path(tmp)
    for mode,level in [('-ffreestanding','-O0'),('-fhosted','-O2')]:
        build('cc',mode,level,str(src),'-o','fp.exe')
        run(mode+' '+level)
    build('cprep',str(src),'-o','fp.i')
    build('cfront','-O2','fp.i','-o','fp.ir')
    build('genobj','-O2','fp.ir','-o','fp.o')
    build('link','fp.o','-o','fp.exe')
    run('split IR')
    (work/'option.c').write_text(src.read_text().replace('#pragma STDC FENV_ACCESS ON',''))
    build('cc','-frounding-math','-O2','option.c','-o','fp.exe')
    run('command line')
    (work/'envthread.c').write_text("""#include <threads.h>
#include <fenv.h>
static int child(void*p){
 if(fegetround()!=FE_DOWNWARD)return 1;
 fesetround(FE_UPWARD);
 return fegetround()==FE_UPWARD?42:2;
}
int main(void){
 thrd_t t;int r;
 if(fesetround(FE_DOWNWARD)||thrd_create(&t,child,0)||thrd_join(t,&r))return 3;
 return fegetround()==FE_DOWNWARD?r:4;
}
""")
    build('cc','-fhosted','envthread.c','-o','envthread.exe')
    result=subprocess.run(runner+[str(work/'envthread.exe')],cwd=work,timeout=30)
    if result.returncode!=42:raise RuntimeError(('thread environment',result.returncode))
    print('Floating environment inheritance and isolation OK')
