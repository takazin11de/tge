"""Check DLL interfaces with the same header for producers and consumers."""
from pathlib import Path
import os
import subprocess
import tempfile
import struct

import hashlib
import shutil
import time
from contextlib import contextmanager

tool = Path("tge.exe").resolve()
timeout = int(os.environ.get("TGE_DLL_TIMEOUT", "60"))
if timeout < 1:
    raise ValueError("TGE_DLL_TIMEOUT must be positive")

@contextmanager
def workspace():
    base=tool.parent/"build"
    base.mkdir(exist_ok=True)
    path=Path(tempfile.mkdtemp(prefix="TGE DLL ",dir=base))
    try:
        yield path
    except BaseException:
        print(f"DLL test failed. Files retained in {path}",flush=True)
        raise
    else:
        shutil.rmtree(path)

def execute(folder, exe, dll):
    import ctypes
    kernel=ctypes.WinDLL("kernel32",use_last_error=True)
    kernel.GetErrorMode.restype=ctypes.c_uint
    kernel.SetErrorMode.argtypes=[ctypes.c_uint]
    kernel.SetErrorMode.restype=ctypes.c_uint
    log=folder/"execution.log"
    def record(text):
        print(text,flush=True)
        with log.open("a",encoding="utf-8") as f:
            print(text,file=f)
    record(f"{folder.name} {exe} + {dll}, timeout={timeout}s, cwd={folder}")
    for name in (exe,dll):
        data=(folder/name).read_bytes()
        record(f"{name} {len(data)} bytes SHA256={hashlib.sha256(data).hexdigest()}")
    start=time.monotonic()
    with (folder/"output.log").open("wb") as output:
        # Inherit the test process's error mode only for this launch.
        # SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX
        previous=kernel.GetErrorMode()
        try:
            kernel.SetErrorMode(previous|0x8003)
            proc=subprocess.Popen([str(folder/exe)],cwd=folder,stdin=subprocess.DEVNULL,
                                  stdout=output,stderr=subprocess.STDOUT)
        except OSError as exc:
            record(f"CreateProcess failed: {exc}")
            raise
        finally:
            kernel.SetErrorMode(previous)
        with proc:
            record(f"PID={proc.pid} launch={time.monotonic()-start:.3f}s")
            try:
                rc=proc.wait(timeout=timeout)
            except subprocess.TimeoutExpired:
                record(f"{exe} timeout after {time.monotonic()-start:.3f}s")
                proc.kill()
                proc.wait()
                raise RuntimeError(f"{folder.name} timed out; see {log}") from None
    detail={0xc0000135:"DLL not found",0xc0000139:"entry point not found",
            0xc000007b:"invalid image format",0xc0000005:"access violation",
            0xc0000142:"DLL initialization failed",1:"initial DLL data mismatch"}
    record(f"exit={rc} (0x{rc&0xffffffff:08X}) expected=42 elapsed={time.monotonic()-start:.3f}s")
    if rc!=42:
        raise RuntimeError(f"{folder.name}: {detail.get(rc&0xffffffff,'unexpected exit')}; see {log}")

with workspace() as work:
    root=work/"staged"
    root.mkdir()
    def select(name):
        folder=work/name
        folder.mkdir()
        for src in ("main.c","sample.c","sample.h"):
            shutil.copyfile(work/"staged"/src,folder/src)
        return folder
    def run(*args, bad=False):
        p = subprocess.run([tool,*args],cwd=root,capture_output=True,timeout=60)
        if (p.returncode != 0) != bad:
            raise RuntimeError((args,p.returncode,p.stdout,p.stderr))
        return p.stdout
    def write(name,src):
        (root/name).write_text(src,encoding="ascii")
    write("sample.h", """
#ifdef BUILD_DLL
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
API extern int counter;
API extern int empty;
API void increment(void);
""")
    write("sample.c", """
#include "sample.h"
#if defined(REMOVED) || !defined(BUILD_DLL) || START != 100
#error command line macros
#endif
int counter=START;
int empty;
void increment(void){counter++;empty+=TWICE(1);}
int hidden(void){return 0;}
""")
    write("main.c", """
#include "sample.h"
int main(void){
 int *p=&counter;
 if(*p!=100||empty!=0)return 1;
 *p=39;increment();return counter+empty;
}
""")
    flags=['-DBUILD_DLL','-D','REMOVED','-U','REMOVED','-DSTART=0','-USTART',
           '-DSTART=100','-DTWICE(x)=((x)+(x))']
    for level in ('-O0','-O2'):
        root=select(level[1:])
        print(f"Checking DLL {level} in {root}",flush=True)
        run('cc',level,*flags,'-c','sample.c','-o','sample.o')
        run('link','-shared','--gc-sections','sample.o','-o','sample.dll')
        run('gendef','sample.dll','-o','sample.def')
        text=(root/'sample.def').read_text()
        assert text.count(' DATA')==2 and 'hidden' not in text and 'increment' in text
        run('cc',level,'-c','main.c','-o','main.o')
        run('link','main.o','libsample.a','-o','main.exe')
        imports=run('imports','main.exe')
        for name in (b'increment',b'empty',b'counter'):
            assert b'sample.dll\t'+name in imports
        image=(root/'main.exe').read_bytes()
        opt=struct.unpack_from('<I',image,60)[0]+24
        iat,size=struct.unpack_from('<II',image,opt+208)
        rva,length,start=struct.unpack_from('<III',image,opt+240+12)
        code=image[start:start+length]
        assert any(code[i:i+2]==bytes([255,21]) and
                   iat<=rva+i+6+struct.unpack_from('<i',code,i+2)[0]<iat+size
                   for i in range(len(code)-5))
        if os.name=='nt':
            (root/"imports.txt").write_bytes(imports)
            execute(root,"main.exe","sample.dll")
    root=work/"staged"
    run('cfront',*flags,'sample.c','-o','api.ir')
    run('genobj','api.ir','-o','api.o')
    run('link','-shared','api.o','--out-implib=custom.a','-o','staged.dll')
    run('cc','main.c','custom.a','-o','staged.exe')
    if os.name=='nt':
        (root/"imports.txt").write_bytes(run("imports","staged.exe"))
        execute(root,"staged.exe","staged.dll")
    write('data.c','__declspec(dllexport) int only;')
    run('cc','-shared','--no-implib','data.c','-o','data.dll')
    assert not (root/'libdata.a').exists()
    run('gendef','data.dll','-o','data.def')
    assert 'only @1 DATA' in (root/'data.def').read_text()
    write('bad.c','__declspec(dllimport) int n=1;')
    run('cc','-c','bad.c',bad=True)
    run('cc','-Uname=2','-c','main.c',bad=True)
    run('cc','-D1x','-c','main.c',bad=True)
    print('DLL attributes, DATA, IAT, import libraries and command-line macros OK')
