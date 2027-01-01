"""Build a DLL and a linked client, then exercise the Windows loader."""
import ctypes
import os
from pathlib import Path
import struct
import subprocess
import tempfile

tool = Path('tge.exe').resolve()
with tempfile.TemporaryDirectory(prefix='tge dll ') as folder:
    root = Path(folder)
    def run(*args, bad=False):
        p = subprocess.run([tool, *args], cwd=root, capture_output=True, timeout=60)
        if bool(p.returncode) != bad:
            raise RuntimeError((args, p.returncode, p.stdout, p.stderr))
        return p.stdout
    def write(name, text):
        (root/name).write_text(text, encoding='ascii')
    write('api.c', '''
static int value=2;
static int *ptr=&value;
static int helper(void){return *ptr;}
int plus(int x){return x+helper();}
int another(void){return 7;}
''')
    write('init.c', '''
int DllMain(void *module,unsigned reason,void *reserved){return 1;}
''')
    write('main.c','int plus(int); int main(void){return plus(40);}')
    run('cc','-shared','-O2','--gc-sections','api.c','-o','sample.dll')
    run('gendef','sample.dll','-o','sample.def')
    exports=(root/'sample.def').read_text()
    assert exports.index('another') < exports.index('plus') and 'helper' not in exports
    data=(root/'sample.dll').read_bytes()
    def u(at):
        return struct.unpack_from('<I',data,at)[0]
    opt=u(60)+24
    assert u(opt+16)==0 and u(opt+112) and u(opt+152) and u(opt+156)>=12
    assert u(opt-4)&0x20000000 and not u(opt-4)&0x10000
    run('def2lib','sample.def','-o','libsample.a')
    run('cc','main.c','libsample.a','-o','main.exe')
    assert b'sample.dll\tplus' in run('imports','main.exe')
    for stem in ('api','init'):
        run('cc','-c',stem+'.c','-o',stem+'.o')
    run('link','-shared','--export=plus','--gc-sections','api.o','init.o','-o','single.dll')
    run('strip','single.dll','-o','small.dll')
    run('gendef','small.dll','-o','small.def')
    names=(root/'small.def').read_text()
    assert 'plus' in names and 'another' not in names and 'DllMain' not in names
    run('link','-shared','--export=missing','api.o','-o','bad.dll',bad=True)
    if os.name=='nt':
        import _ctypes
        assert subprocess.run([root/'main.exe'],cwd=root,timeout=15).returncode==42
        a=ctypes.WinDLL(str(root/'sample.dll'))
        try:
            b=ctypes.WinDLL(str(root/'small.dll'))
            try:
                assert a.plus(40)==42 and b.plus(10)==12
            finally:
                _ctypes.FreeLibrary(b._handle)
        finally:
            _ctypes.FreeLibrary(a._handle)
        print('Windows DLL loading and calls OK')
    print('DLL exports, relocations directory and import library OK')
