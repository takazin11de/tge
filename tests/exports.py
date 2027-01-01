"""Compile every Windows import by address, verify the generated PE and check local Windows exports."""
import ctypes
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
cc=sys.argv[1:] or [str(root/'tge.exe')]
exports={p.stem+'.dll':set(p.read_text().split()) for p in (root/'tools/exports').glob('*.txt') if p.stem!='ucrtbase'}
names=sorted({x for group in exports.values() for x in group})
headers=sorted(p.name for p in (root/'include').glob('*.h') if '<_wcc_win.h>' in p.read_text())
includes=''.join('#include <'+h+'>\n' for h in headers)
source=includes+'#undef GetEnvironmentStrings\n'+'\n'.join('static typeof(&'+x+') ref'+str(i)+' = &'+x+';' for i,x in enumerate(names))+'\nint main(void){return 42;}\n'
def imports(data):
    def u32(i):return struct.unpack_from('<I',data,i)[0]
    pe=u32(60)
    def offset(rva):
        for i in range(struct.unpack_from('<H',data,pe+6)[0]):
            at=pe+24+struct.unpack_from('<H',data,pe+20)[0]+40*i
            _,start,size,raw=struct.unpack_from('<IIII',data,at+8)
            if start<=rva<start+size:return raw+rva-start
        raise ValueError('invalid PE offset')
    def name(rva):
        start=offset(rva)
        return data[start:data.index(0,start)].decode('ascii')
    table={}
    at=offset(u32(pe+24+120))
    while u32(at+12):
        dll=name(u32(at+12)).lower()
        idx=offset(u32(at) or u32(at+16))
        syms=table.setdefault(dll,set())
        while u32(idx):
            syms.add(name(u32(idx)+2))
            idx+=8
        at+=20
    return table

with tempfile.TemporaryDirectory() as d:
    for mode in ('unicode','ansi'):
        src=Path(d)/(mode+'.c')
        exe=src.with_suffix('.exe')
        src.write_text(('#undef UNICODE\n#undef _UNICODE\n' if mode=='ansi' else '')+source,encoding='ascii')
        subprocess.run(cc+['cc']+[str(src),'-o',str(exe)],check=True,timeout=90)
        actual=imports(exe.read_bytes())
        if actual!=exports:
            raise ValueError({k:sorted(actual.get(k,set())^exports.get(k,set())) for k in set(actual)|set(exports) if actual.get(k)!=exports.get(k)})
        print(mode,len(names),'Win32 symbol imports OK')
def controls_v6():
    # TaskDialog[Indirect] is exported by the side-by-side v6 assembly.
    # Activate it for this lookup only; keep checking all required names.
    from ctypes import wintypes as wt
    class ActCtx(ctypes.Structure):
        _fields_=[('cbSize',wt.DWORD),('dwFlags',wt.DWORD),('source',wt.LPCWSTR),
                  ('arch',wt.WORD),('lang',wt.WORD),('dir',wt.LPCWSTR),
                  ('resource',wt.LPCWSTR),('app',wt.LPCWSTR),('module',wt.HMODULE)]
    kernel=ctypes.WinDLL('kernel32.dll',use_last_error=True,winmode=0x800)
    kernel.CreateActCtxW.argtypes=[ctypes.POINTER(ActCtx)]
    kernel.CreateActCtxW.restype=wt.HANDLE
    kernel.ActivateActCtx.argtypes=[wt.HANDLE,ctypes.POINTER(ctypes.c_size_t)]
    kernel.DeactivateActCtx.argtypes=[wt.DWORD,ctypes.c_size_t]
    kernel.ReleaseActCtx.argtypes=[wt.HANDLE]
    kernel.ReleaseActCtx.restype=None
    with tempfile.TemporaryDirectory() as tmp:
        manifest=Path(tmp)/'controls.manifest'
        manifest.write_text('''<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
<assemblyIdentity type="win32" name="TGE.ExportTest" version="1.0.0.0" processorArchitecture="amd64"/>
<dependency><dependentAssembly>
<assemblyIdentity type="win32" name="Microsoft.Windows.Common-Controls" version="6.0.0.0"
 processorArchitecture="amd64" publicKeyToken="6595b64144ccf1df" language="*"/>
</dependentAssembly></dependency></assembly>''',encoding='utf-8')
        ctx=ActCtx()
        ctx.cbSize=ctypes.sizeof(ctx)
        ctx.source=str(manifest.resolve())
        handle=kernel.CreateActCtxW(ctypes.byref(ctx))
        if handle==ctypes.c_void_p(-1).value:raise ctypes.WinError(ctypes.get_last_error())
        cookie=ctypes.c_size_t()
        try:
            if not kernel.ActivateActCtx(handle,ctypes.byref(cookie)):
                raise ctypes.WinError(ctypes.get_last_error())
            try:
                return ctypes.WinDLL('comctl32.dll',winmode=0x800)
            finally:
                if not kernel.DeactivateActCtx(0,cookie):
                    raise ctypes.WinError(ctypes.get_last_error())
        finally:
            kernel.ReleaseActCtx(handle)

if os.name=='nt':
    missing=[]
    for dll,syms in sorted(exports.items()):
        lib=ctypes.WinDLL(dll,winmode=0x800)
        if dll=='comctl32.dll' and not hasattr(lib,'TaskDialogIndirect'):
            lib=controls_v6()
        for sym in sorted(syms):
            try:lib[sym]
            except AttributeError:missing.append(dll+"!"+sym)
    if missing:raise SystemExit("Missing Windows exports: "+", ".join(missing))
    print('System DLL names resolved on Windows')
