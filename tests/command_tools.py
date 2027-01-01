"""End-to-end import, export and resource checks, without loading input DLLs."""
import json
import shutil
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(root/'tools'))
from pe import PE

def run(*args, reject=False):
    p=subprocess.run(args,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=45)
    if (p.returncode not in (1,2) if reject else p.returncode!=0):
        raise RuntimeError((args,p.returncode,p.stdout[:500]))
    return p.stdout

def tool(*args, **options):
    return run(standalone,*args,**options)

def fixture(bits):
    """Small PE with exports (one hole, a forwarder, data, NONAME) and both import kinds."""
    b=bytearray(0x800)
    def put(off,fmt,*xs):
        struct.pack_into('<'+fmt,b,off,*xs)
    b[:2]=b'MZ'
    put(60,'I',128)
    size=240 if bits==64 else 224
    put(128,'4sHH12xHH',b'PE\0\0',0x8664 if bits==64 else 332,2,size,0x2002)
    opt=152
    put(opt,'H',523 if bits==64 else 267)
    put(opt+60,'I',512)
    directory=opt+size-128
    put(directory-4,'I',16)
    put(directory,'IIII',0x1000,0x100,0x1100,40)
    put(directory+13*8,'II',0x1200,64)
    put(opt+size,'8sIIII12xI',b'.rdata',1024,4096,1024,512,0x40000040)
    put(opt+size+40,'8sIIII12xI',b'.text',512,8192,512,1536,0x60000020)
    put(512,'12x7I',0x1090,7,5,3,0x1040,0x1060,0x1070)
    put(0x240,'5I',8192,0,8193,0x10c0,0x1300)
    put(0x260,'3I',0x10a0,0x10a8,0x10b0)
    put(0x270,'3H',0,3,4)
    for off,s in [(0x290,b'tiny.dll'),(0x2a0,b'Foo'),(0x2a8,b'Pass'),(0x2b0,b'Value'),
                  (0x2c0,b'other.Add'),(0x340,b'outer.dll'),(0x382,b'Entry')]:
        b[off:off+len(s)]=s
    put(0x300,'5I',0,0,0,0x1140,0x1150)
    put(0x350,'Q' if bits==64 else 'I',0x1180)
    put(0x400,'8I',1,0x1140,0,0x1260,0x1250,0,0,0)
    put(0x450,'Q' if bits==64 else 'I',(1<<(bits-1))+42)
    return b

def resources(pe):
    base,size=pe.directory(2)
    found={}
    def walk(offset,keys):
        assert offset<size
        strings,n=pe.read('HH',base+offset+12)
        assert strings==0 and n
        previous=-1
        for i in range(n):
            key,ptr=pe.read('II',base+offset+16+i*8)
            assert key>previous
            previous=key
            if len(keys)<2:
                assert ptr>>31
                walk(ptr&0x7fffffff,keys+(key,))
            else:
                assert ptr<size
                rva,length=pe.read('II',base+ptr)
                assert base<=rva and rva+length<=base+size
                start,end=pe.span(rva)
                assert start+length<=end
                found[keys+(key,)]=pe.data[start:start+length]
    walk(0,())
    return found

with tempfile.TemporaryDirectory() as folder:
    d=Path(folder)
    cc=root/'tge.exe'
    isolated=d/'standalone tools'
    isolated.mkdir()
    standalone=isolated/'tge.exe'
    shutil.copy2(cc,standalone)
    src=d/'main.c'
    exe=d/'test.exe'
    dll=d/'tiny.dll'
    for bits in (32,64):
        dll.write_bytes(fixture(bits))
        result=json.loads(tool('imports',dll,'--json'))
        assert [(r['dll'],r['kind'],r['name'],r['ordinal']) for r in result]==[
            ('outer.dll','normal','Entry',None),('outer.dll','delay',None,42)]
    tool('gendef',dll)
    df=d/'tiny.def'
    contents=df.read_text()
    assert 'Foo @7' in contents and 'ordinal_9 @9 NONAME' in contents
    assert 'Pass @10 ; forwarded to other.Add' in contents and 'Value @11 DATA' in contents
    tool('def2lib',df)
    src.write_text('int Foo(void); int ordinal_9(void); int main(void){return Foo()+ordinal_9();}')
    run(cc,'cc',src,d/'libtiny.a','-o',exe)
    result=json.loads(tool('imports',exe,'--json'))
    assert {(r['dll'],r['name'],r['ordinal']) for r in result}=={('tiny.dll','Foo',None),('tiny.dll',None,9)}
    assert b'#9' in tool('imports',exe)
    # Exercise the native commands without any sibling headers, libraries or scripts.
    # Compare leaf names only. Directory enumeration can spell the parent
    # differently on MSYS2. Reject extra entries, including hidden files.
    entries=sorted(os.listdir(isolated))
    if entries != [standalone.name] or not standalone.is_file():
        raise AssertionError(f'Expected only {standalone.name!r} in {isolated!s}, found {entries!r}')
    report=d/'imports list.json'
    tool('imports','--json',dll,'--output',report)
    assert json.loads(report.read_bytes())==list(PE(dll.read_bytes()).imports())
    tool('imports',dll,'-o',dll,reject=True)
    assert dll.read_bytes()==fixture(64)
    alias=d/'exports only.def'
    alias.write_bytes(b'\xef\xbb\xbfEXPORTS\r\n Alias = Foo @12\r\n Hidden PRIVATE\r\n Ord @17 NONAME ; test\r\n')
    target=d/'new lib.a'
    tool('def2lib',alias,'--dll','override','-o',target)
    content=target.read_bytes()
    assert b'Alias\0override.dll\0' in content and b'Hidden' not in content
    assert b'Ord\0override.dll\0' in content
    tool('gendef',dll,'--dll','new.dll','-o',alias)
    assert alias.read_text().startswith('LIBRARY new.dll')
    for invalid in ['Bad @65536','Bad @1 @2','Dup\n Dup','"bad','Wrong UNKNOWN']:
        alias.write_text('LIBRARY check.dll\nEXPORTS\n '+invalid)
        tool('def2lib',alias,'-o',target,reject=True)
        assert target.read_bytes()==content
    print('Standalone native PE commands OK')
    dll.write_bytes(fixture(64)[:480])
    tool('gendef',dll,reject=True)
    df.write_text('LIBRARY invalid.dll\nEXPORTS\nBad NONAME\n')
    tool('def2lib',df,reject=True)
    print('PE32/PE32+ exports, import archive, named, ordinal and delay imports OK')
    src.write_text('int main(void){return 0;}')
    script=d/'test.rc'
    raw=b'abcd\0z'
    (d/'test.bin').write_bytes(raw)
    dib=struct.pack('<IiiHH6I',40,1,1,1,32,0,4,0,0,0,0)+bytes(4)
    (d/'test.bmp').write_bytes(struct.pack('<2sIII',b'BM',len(dib)+14,0,54)+dib)
    ico=bytearray(dib+bytes(4))
    struct.pack_into('<i',ico,8,2)
    (d/'test.ico').write_bytes(struct.pack('<HHH4BHHII',0,1,1,1,1,0,0,1,32,len(ico),22)+ico)
    script.write_text('''#define PAYLOAD 25
// IDs can repeat across languages
PAYLOAD RCDATA "test.bin"
1 ICON "test.ico"
2 BITMAP "test.bmp"
1 MANIFEST "test.bin"
LANGUAGE 17,1
PAYLOAD RCDATA BEGIN 0x1234, 0x87654321L END
3 RCDATA { 7, 9 }
STRINGTABLE BEGIN
16 "日本語"
END
STRINGTABLE {17, L"ABC😀"}
''',encoding='utf-8')
    run(cc,'cc',src,'-rc',script,'-o',exe)
    r=resources(PE(exe.read_bytes()))
    assert len(r)==8 and r[10,25,0]==raw and r[24,1,0]==raw and r[2,2,0]==dib
    assert r[10,25,1041]==struct.pack('<HI',0x1234,0x87654321)
    assert r[10,3,1041]==struct.pack('<HH',7,9)
    assert r[6,2,1041]==b'\x03\0'+'日本語'.encode('utf-16le')+b'\x05\0'+'ABC😀'.encode('utf-16le')+bytes(28)
    idx=struct.unpack_from('<H',r[14,1,0],18)[0]
    assert r[3,idx,0]==ico
    for bad in ['1 RCDATA {1}\n1 RCDATA {2}', '1 ICON "test.bin"', '1 RCDATA {65536}']:
        script.write_text(bad)
        run(cc,'cc',src,'-rc',script,'-o',exe,reject=True)
    print('PE resource tree and invalid resource diagnostics OK')
    if os.name=='nt':
        native=Path(os.environ['SystemRoot'])/'System32'/'kernel32.dll'
        tool('gendef',native,'-o',df)
        tool('def2lib',df,'-o',d/'custom.a')
        src.write_text('unsigned long GetCurrentProcessId(void); int main(void){return !GetCurrentProcessId();}')
        run(cc,'cc',src,d/'custom.a','-o',exe)
        assert b'GetCurrentProcessId' in tool('imports',exe)
        run(exe)
        print('Windows Kernel32 DLL round trip OK')
