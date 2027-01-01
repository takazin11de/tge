"""Exercise direct PE, split COFF, IR, archive and resource layouts."""
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

cc = Path(sys.argv[1] if len(sys.argv)>1 else "tge.exe").resolve()
runner = os.getenv("TGE_RUNNER")


def run(*args):
    subprocess.run([cc, *args], cwd=wd, check=True, timeout=60)


def check(name, obj=False, gc=True):
    path = wd / name
    b = path.read_bytes()
    head = 0 if obj else struct.unpack_from("<I", b, 60)[0]+4
    count = struct.unpack_from("<H", b, head+2)[0]
    start = head+20+struct.unpack_from("<H", b, head+16)[0]
    sections = {}
    for j in range(count):
        off = start+40*j
        key, size, rva, raw, ptr, flags = struct.unpack_from("<8sIIII12xI", b, off)
        sections[key.rstrip(b"\0")] = (size, raw, ptr, flags)
    size, raw, ptr, flags = sections[b".bss"]
    assert not ptr and flags & 0x80 and not flags & 0x40
    if obj:
        assert raw >= 1048576 and len(b) < 65536
    else:
        assert not raw and size >= 1048576 and len(b) < 65536
        assert (b"unused_function" in b) != gc
        assert (b"DROP_UNUSED_DATA" in b) != gc
        assert (size < 2097152) == gc
        if name == "rc.exe":
            assert b".rsrc" in sections and b"resource_payload" in b
        if runner or os.name == "nt":
            r = subprocess.run(([runner] if runner else [])+[path], cwd=wd, timeout=20)
            assert r.returncode == 42, (name, r.returncode)


with tempfile.TemporaryDirectory() as folder:
    wd = Path(folder)
    (wd/"a.c").write_text("""
extern unsigned char buf[];
int compute(int);
int (*callback)(int)=compute;
unsigned char *end=buf+1048575;
int main(void){
 if(*end||buf[0])return 1;
 *end=40;
 return callback(*end);
}
""")
    (wd/"b.c").write_text("""
unsigned char buf[1048576]={0};
unsigned char unused_buffer[2097152];
char unused_text[]="DROP_UNUSED_DATA";
int unused_function(void){return unused_text[0]+unused_buffer[0];}
static int two=2;
static int *ptr=&two;
int compute(int x){return x+*ptr;}
""")
    run("cc", "a.c", "b.c", "-o", "all.exe")
    check("all.exe", gc=False)
    run("cc", "--gc-sections", "a.c", "b.c", "-o", "direct.exe")
    check("direct.exe")
    run("cc", "-c", "a.c")
    run("cc", "-c", "b.c")
    check("b.o", obj=True)
    run("link", "--gc-sections", "a.o", "b.o", "-o", "split.exe")
    check("split.exe")
    flags = ("-ffunction-sections", "-fdata-sections")
    run("cc", *flags, "-c", "b.c", "-o", "compat.o")
    run("archive", "-o", "libcompat.a", "compat.o")
    run("cc", *flags, "a.o", "libcompat.a", "-o", "keep.exe")
    check("keep.exe", gc=False)
    for driver in ("cc", "link"):
        out = driver + "-compat.exe"
        run(driver, *flags, "-Wl,--gc-sections", "a.o", "libcompat.a", "-o", out)
        check(out)
        assert (wd/out).read_bytes() == (wd/"split.exe").read_bytes()
    run("cfront", "b.c", "-o", "b.ir")
    run("genobj", "b.ir", "-o", "ir.o")
    check("ir.o", obj=True)
    run("archive", "-o", "libb.a", "ir.o")
    (wd/"payload.bin").write_bytes(b"resource_payload")
    (wd/"test.rc").write_text('101 RCDATA "payload.bin"\n')
    run("link", "--gc-sections", "a.o", "libb.a", "-rc", "test.rc", "-o", "rc.exe")
    check("rc.exe")
print("PE and COFF zero-fill, section GC, IR, archives and resources OK")
