"""Expand public control macros and link both modes. Never run GUI operations."""
import csv
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
with (root/'tools/sdk/public_symbols.csv').open(encoding='utf8') as f:
    names = sorted({n for h,c,n in csv.reader(f) if h=='windowsx'})
if len(names)!=125:
    raise SystemExit('Unexpected windowsx.h index')
source = (root/'tests/controls.c').read_text(encoding='ascii')
for name in names:
    if name+'(' not in source:
        raise SystemExit('Missing macro exercise '+name)
with tempfile.TemporaryDirectory() as d:
    path = Path(d)/'controls.c'
    for mode,prefix in [('ansi','#undef UNICODE\n#undef _UNICODE\n'),('unicode','#ifndef UNICODE\n#define UNICODE 1\n#endif\n')]:
        path.write_text(prefix+source,encoding='ascii')
        subprocess.run([str(root/'tge.exe'),'cc',str(path),'-o',str(path.with_suffix('.exe'))],check=True)
        print(mode,len(names),'windowsx macros compiled')
