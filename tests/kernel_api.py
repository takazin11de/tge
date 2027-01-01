"""Build both character modes and run the Win32 tests on Windows."""
from pathlib import Path
import subprocess
import tempfile
import os

root = Path(__file__).resolve().parents[1]
cc = str(root/'tge.exe')
headers = ['fileapi','memoryapi','processthreadsapi','synchapi','winbase',
           'processenv','sysinfoapi','libloaderapi','ioapiset','namedpipeapi']
with tempfile.TemporaryDirectory() as tmp:
    src = Path(tmp)/'kernel_api.c'
    exe = src.with_suffix('.exe')
    for header in headers:
        src.write_text('#include <'+header+'.h>\nint main(void){return 0;}\n',encoding='ascii')
        subprocess.run([cc,'cc',str(src),'-o',str(exe)],check=True)
    print(len(headers),'standalone Kernel32 headers OK')
    for mode in ['ansi','unicode']:
        pre = '#undef UNICODE\n#undef _UNICODE\n'
        if mode=='unicode':
            pre += '#define UNICODE 1\n#define _UNICODE 1\n'
        src.write_text(pre+(root/'tests/kernel_api.c').read_text(encoding='ascii'),encoding='ascii')
        subprocess.run([cc,'cc',str(src),'-o',str(exe)],check=True)
        if os.name=='nt':
            subprocess.run([str(exe)],timeout=15,check=True)
            print(mode,'Kernel32 execution OK')
        else:
            print(mode,'Kernel32 compiled, execution requires Windows')
