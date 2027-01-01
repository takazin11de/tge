"""Check TGE PE64 import descriptors and, on Windows, resolve exports."""
import ctypes
import re
import os
import struct
import sys
from pathlib import Path

def check(path, *, allow_kernel32=False):
    data = Path(path).read_bytes()
    def read(fmt, pos):
        return struct.unpack_from('<'+fmt, data, pos)
    pe, = read('I', 60)
    if data[pe:pe+4] != b'PE\0\0' or read('H',pe+4)[0] != 0x8664:
        raise ValueError('expected x64 PE')
    n, = read('H', pe+6)
    size, = read('H',pe+20)
    opt = pe+24
    if read('H',opt)[0] != 0x20b:
        raise ValueError('expected PE32+')
    def offset(addr):
        for i in range(n):
            va, length, start = read('III', opt+size+i*40+12)
            if va <= addr < va+length:
                return start+addr-va
        raise ValueError(f'bad RVA {addr:x}')
    def string(addr):
        pos = offset(addr)
        return data[pos:data.index(b'\0',pos)].decode('ascii')
    if read('I',opt+112+13*8)[0]:
        raise ValueError('unexpected delay imports')
    rva, = read('I',opt+120)
    names = []
    if rva:
        pos = offset(rva)
        while True:
            lookup, _, _, dll, iat = read('5I',pos)
            if not dll:
                break
            lib = string(dll).lower()
            is_crt = lib == 'ucrtbase.dll' or re.fullmatch(r'api-ms-win-crt-[a-z0-9-]+-l[0-9]+-[0-9]+-[0-9]+\.dll',lib)
            if not is_crt and not (allow_kernel32 and lib == 'kernel32.dll'):
                raise ValueError(f'{path}: unexpected library {lib}')
            idx = offset(lookup or iat)
            while True:
                hint, = read('Q',idx)
                if not hint:
                    break
                names.append((lib,string(hint+2)))
                idx += 8
            pos += 20
    if os.name == 'nt':
        loaded = {}
        missing = []
        for lib,name in names:
            if lib not in loaded:
                loaded[lib] = ctypes.WinDLL(lib, winmode=0x800)
            try:
                loaded[lib][name]
            except AttributeError:
                missing.append(f'{lib}!{name}')
        if missing:
            raise RuntimeError(f'{path}: missing DLL exports: '+', '.join(missing))
    print(path, 'UCRT/Kernel32 imports' if allow_kernel32 else 'UCRT imports',len(names))
    return names

if __name__ == '__main__':
    for arg in sys.argv[1:] or ['tge.exe']:
        driver = Path(arg).name.lower() == 'tge.exe'
        imports = check(arg, allow_kernel32=driver)
        if driver:
            kernel = [name for dll, name in imports if dll == 'kernel32.dll']
            expected = {"GetModuleFileNameA","GetFullPathNameA","GetStdHandle","ReadFile","WriteFile",
                        "CreatePipe","SetHandleInformation","CreateProcessA","CloseHandle",
                        "WaitForSingleObject","GetExitCodeProcess","MoveFileExA","DeleteFileA"}
            if set(kernel) != expected:
                raise ValueError(f'{arg}: unexpected Kernel32 imports {kernel}')
