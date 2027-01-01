"""Standalone linker, lazy archive selection and resolution across archives."""
import os, subprocess, tempfile, shutil
from pathlib import Path
root=Path(__file__).resolve().parents[1]
runner=[str(Path(os.environ['TGE_RUNNER']).resolve())] if os.environ.get('TGE_RUNNER') else []
def run(tool,*args,bad=False):
    p=subprocess.run(runner+[str(tool)]+([] if args[0]=='archive' else ['link' if tool==ld else 'cc'])+list(args),cwd=work,timeout=30,capture_output=True)
    if p.returncode!=int(bad):
        raise RuntimeError((tool,args,p.returncode,p.stdout,p.stderr))
def execute():
    p=subprocess.run(runner+[str(work/'app.exe')],cwd=work,timeout=20)
    if p.returncode!=42: raise RuntimeError(('exit',p.returncode))
with tempfile.TemporaryDirectory() as tmp:
    work=Path(tmp)
    cc=root/'tge.exe'
    # Exercise the standalone binary with neither compiler nor headers beside it.
    ld=work/'tge.exe'
    shutil.copy2(root/'tge.exe',ld)
    sources={
      'app':'int start(void); int (*fn)(void)=start; int main(void){return fn();}',
      'start':'int helper(void); int start(void){return helper()+2;}',
      'helper':'extern int constant_value; int helper(void){return constant_value;}',
      'long-name for shared data':'int constant_value=40;',
      'unused':'int unavailable(void); int unused(void){return unavailable();}',
      'duplicate':'int start(void){return 99;}',
      'runtime':'#include <stdio.h>\nint main(void){puts("TGE UCRT");return 42;}'
    }
    for name,src in sources.items():
        source=work/(name+'.c')
        source.write_text(src,encoding='ascii')
        run(cc,'-c',source.name)
        source.unlink()
    run(cc,'archive','-o','libfirst.a','unused.o','long-name for shared data.o','start.o')
    run(ld,'archive','-o','second.lib','helper.o')
    run(ld,'archive','-o','other.lib','duplicate.o')
    # Explicit inclusion of the unused member must fail.
    run(ld,'app.o','unused.o','libfirst.a','second.lib','-o','app.exe',bad=True)
    for name in sources:
        if name not in ('app','runtime'):(work/(name+'.o')).unlink()
    run(ld,'app.o','second.lib','libfirst.a','other.lib','-o','app.exe')
    execute()
    run(ld,'-L.','-lfirst','app.o','-lsecond','-o','app.exe')
    execute()
    run(cc,'app.o','libfirst.a','second.lib','-o','app.exe')
    execute()
    run(ld,'app.o','libfirst.a',bad=True)
    run(ld,'missing.c',bad=True)
    run(ld,'runtime.o','-L',str(root/'lib'),'-o','app.exe')
    execute()
    (work/'broken.a').write_bytes((work/'libfirst.a').read_bytes()[:-3])
    run(ld,'app.o','broken.a',bad=True)
print('TGE standalone linking, lazy .a/.lib members and transitive references OK')
