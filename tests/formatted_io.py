"""Run Windows x64 formatter integration and front-end warning tests."""
from pathlib import Path
import os, subprocess, tempfile
from verify_ucrt import check

root=Path(__file__).resolve().parents[1]
runner=[os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
def cc(*args,fail=False):
    p=subprocess.run(runner+[str(root/'tge.exe'),'cc',*args],cwd=work,
                     capture_output=True,timeout=60)
    report=p.stdout+p.stderr
    if p.returncode!=int(fail):raise RuntimeError((args,p.returncode,report))
    return report

with tempfile.TemporaryDirectory() as tmp:
    work=Path(tmp)
    for mode,level in [('-ffreestanding','-O0'),('-fhosted','-O2')]:
        cc(mode,level,'-Wformat','-Werror',str(root/'tests/formatted_io.c'),'-o','fmt.exe')
        check(work/'fmt.exe')
        rc=subprocess.run(runner+[str(work/'fmt.exe')],cwd=work,timeout=30).returncode
        if rc!=42:raise RuntimeError((mode,level,'formatted_io.c exit',rc))
    for expr in ['printf("%d","x")','printf("%b",1.0)','printf("%w64d",1)',
                 'printf("%wf24d",1)','printf("%*b",1.0,3u)','printf("%d")',
                 'printf("%%",1)','printf("%")','scanf("%b",&i)',
                 'sscanf("1","%w16d",&i)','wprintf(L"%s",2)','printf("%q",0)']:
        (work/'bad.c').write_text('#include <wchar.h>\nint main(void){int i=0;'+expr+';return i;}')
        base=['-fsyntax-only','bad.c']
        if b'[-Wformat]' not in cc(*base,'-Wformat'):raise RuntimeError(expr)
        cc(*base,'-Wformat','-Werror',fail=True)
        cc(*base,'-Wall','-Wno-format','-Werror')
    print('C23 binary formats, fixed widths, mixed I/O and -Wformat OK')
