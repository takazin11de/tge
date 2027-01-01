"""Exercise imports, generic aliases and local-only Windows API calls."""
import os, subprocess, tempfile
from pathlib import Path
here=Path(__file__).resolve().parent
root=here.parent
runner=[os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
with tempfile.TemporaryDirectory() as d:
    temp=Path(d)
    for mode in ('ansi','unicode'):
        prefix=('#undef UNICODE\n#undef _UNICODE\n' if mode=='ansi' else
                '#ifndef UNICODE\n#define UNICODE 1\n#endif\n')
        src=temp/(mode+'.c')
        exe=src.with_suffix('.exe')
        src.write_text(prefix+(here/'windows_api.c').read_text(),encoding='ascii')
        for opt in ('-O0','-O2'):
            subprocess.run([str(root/'tge.exe'),'cc',opt,'-I',str(here),str(src),'-o',str(exe)],check=True,timeout=60)
            if os.name=='nt' or runner:
                print(mode,opt,'WinAPI starting',flush=True)
                try:
                    proc=subprocess.run(runner+[str(exe)],stderr=subprocess.PIPE,timeout=30)
                except subprocess.TimeoutExpired as exc:
                    trace=(exc.stderr or b'').decode(errors='replace').strip()
                    raise RuntimeError(f'{mode} {opt}: timeout; calls started:\n{trace or "no trace before timeout"}') from exc
                rc=proc.returncode
                trace=proc.stderr.decode(errors='replace').strip()
                if rc!=42:
                    raise RuntimeError(f'{mode} {opt}: WinAPI exit {rc} (see tests/windows_api.c)\n{trace}')
                print(mode,opt,'WinAPI local calls OK',flush=True)
            else:
                print(mode,opt,'WinAPI compiled, execution requires Windows')
