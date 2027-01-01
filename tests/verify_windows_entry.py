"""Verify the two Win64 sample images, including thunk terminators."""
import sys,os,struct,ctypes
from pathlib import Path
def check(file,gui):
    b=Path(file).read_bytes()
    def read(fmt,i):return struct.unpack_from('<'+fmt,b,i)
    opt=read('I',60)[0]+24
    assert read('H',opt+68)[0]==(2 if gui else 3)
    def pos(r):
        for i in range(read('H',opt-18)[0]):
            base,size,raw=read('III',opt+240+40*i+12)
            if base<=r<base+size:return raw+r-base
        raise ValueError(hex(r))
    def name(p):return b[p:b.index(b'\0',p)].decode('ascii')
    r,size=read('II',opt+120)
    current,length=read('II',opt+208)
    end=current+length
    table={}
    for d in range(0,size-20,20):
        t,_,_,n,a=read('5I',pos(r+d))
        dll=name(pos(n))
        assert a==current and dll not in table
        table[dll]=set()
        while True:
            k,=read('Q',pos(t))
            assert k==read('Q',pos(current))[0]
            t+=8
            current+=8
            if not k:break
            table[dll].add(name(pos(k)+2))
    assert current==end and not any(read('5I',pos(r+size-20)))
    expected={'user32':'CreateWindowExW','gdi32':'TextOutW','kernel32':'GetModuleHandleW'} if gui else {
        'ucrtbase':'__stdio_common_vfprintf','kernel32':'GetCommandLineW','user32':'GetDC','gdi32':'CreateSolidBrush',
        'advapi32':'RegOpenKeyExW','shell32':'CommandLineToArgvW','comdlg32':'CommDlgExtendedError',
        'comctl32':'InitCommonControlsEx','ws2_32':'WSAStartup','ole32':'CoCreateGuid','oleaut32':'SysAllocString',
        'winmm':'timeGetTime','dwmapi':'DwmIsCompositionEnabled'}
    assert len(table)==len(expected)
    for key,symbol in expected.items():
        dll=key+'.dll'
        assert symbol in table[dll]
        if os.name=='nt':
            lib=ctypes.WinDLL(dll,winmode=0x800)
            for func in table[dll]:lib[func]
    print(file,len(table),'DLLs OK')
if __name__=='__main__':
    check(sys.argv[1],True)
    check(sys.argv[2],False)
