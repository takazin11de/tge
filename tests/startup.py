"""Run from the TGE project root, with Python 3.8+."""
from pathlib import Path
import os, subprocess, sys, struct, ctypes
from verify_ucrt import check
cc=sys.argv[1:] or [str(Path('tge.exe').resolve())]
Path('build').mkdir(exist_ok=True)
for name,arg in [('wide_startup','日本'),('gui_startup','日本'),('ansi_startup','AB')]:
    exe=Path('build')/(name+'.exe')
    gui=name!='wide_startup'
    subprocess.run(cc+['cc']+(['-mwindows'] if gui else [])+['tests/'+name+'.c','-o',str(exe)],check=True)
    b=exe.read_bytes()
    pe=struct.unpack_from('<I',b,60)[0]
    assert struct.unpack_from('<H',b,pe+24+68)[0]==(2 if gui else 3)
    if not gui:check(exe)
    else:
        for dll,names in [('kernel32.dll',['GetStartupInfoW','GetModuleHandleW']),
                          ('ucrtbase.dll',['exit','_get_'+('wide' if name=='gui_startup' else 'narrow')+'_winmain_command_line'])]:
            assert dll.encode()+b'\0' in b
            for fn in names:
                assert fn.encode()+b'\0' in b
                if os.name=='nt':ctypes.WinDLL(dll,winmode=0x800)[fn]
    cmd=[os.environ['TGE_RUNNER']] if 'TGE_RUNNER' in os.environ else []
    status=subprocess.run(cmd+[str(exe.resolve()),arg],timeout=10).returncode
    if status!=42:raise RuntimeError((name,status))
    print(name,'OK')
