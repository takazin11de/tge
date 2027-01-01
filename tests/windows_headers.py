"""Standalone C headers and Win64 COM integration."""
from pathlib import Path
import os, subprocess, tempfile
root=Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as tmp:
    src=Path(tmp)/'check.c'
    exe=src.with_suffix('.exe')
    for mode in ('ansi','unicode'):
        prefix='#undef UNICODE\n#undef _UNICODE\n' if mode=='ansi' else '#define UNICODE 1\n#define _UNICODE 1\n'
        def build(s):
            src.write_text(prefix+s,encoding='ascii')
            subprocess.run([str(root/'tge.exe'),'cc',str(src),'-o',str(exe)],check=True)
        for h in 'winsvc setupapi winhttp iptypes iphlpapi commctrl wincrypt winbase oleauto winnt winuser d2d1 dwrite wincodec dxgi d3d11 dcomp'.split():
            print(mode,h,flush=True)
            build('#define COBJMACROS\n#include <'+h+'.h>\nint main(void){return 0;}\n')
        build('#include <wincodec.h>\nHRESULT (*mapSchema)(REFGUID,LPWSTR,UINT,WCHAR*,UINT*) = &WICMapSchemaToName;\nint main(void){return 0;}\n')
        build(Path(__file__).with_suffix('.c').read_text())
        if os.name=='nt':
            subprocess.run([str(exe)],check=True)
            print(mode,'WinAPI runtime OK')
        else:print(mode,'WinAPI linked, runtime requires Windows')
