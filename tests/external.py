"""Check the installed compiler in isolation, leaving the real installation intact."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
compiler = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else root / "tge.exe"
with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    sdk = work / "installed tge"
    sdk.mkdir()
    exe = sdk / compiler.name
    shutil.copy2(compiler, exe)
    source = work / "probe.c"
    output = work / "probe.exe"

    def check(code, *flags, expected=0):
        source.write_text(code, encoding="ascii")
        output.unlink(missing_ok=True)
        result = subprocess.run([str(exe), 'cc', *flags, str(source), "-o", str(output)],
                                cwd=work, capture_output=True, timeout=30)
        if result.returncode != expected or (expected == 0 and not output.exists()):
            raise RuntimeError((code, flags, result.returncode, result.stdout, result.stderr))

    sample = "#include <stdio.h>\nint main(void){return puts(\"external\");}"
    check(sample, expected=1)
    shutil.copytree(root / "include", sdk / "include")
    check(sample, expected=1)
    shutil.copytree(root / "lib", sdk / "lib")
    check(sample)
    assert b"puts\0" in output.read_bytes()
    for header in (sdk / "include").glob("*.h"):
        check(f"#include <{header.name}>\nint main(void){{return 42;}}")
    (sdk / "include/stdio.h").unlink()
    check(sample, expected=1)
    check(sample, "-I", str(root / "include"))
    (sdk / "lib/libkernel32.a").unlink()
    sample = "#include <windows.h>\nint main(void){return GetTickCount();}"
    check(sample, expected=1)
    check(sample, "-L", str(root / "lib"))
    direct = "unsigned long GetTickCount(void); int main(void){return GetTickCount();}"
    check(direct, expected=1)
    check(direct, str(root / "lib/libkernel32.a"))
    check(direct, "-L", str(root / "lib"), "-lkernel32")
    assert b"GetTickCount\0" in output.read_bytes()
    (work / "bad.a").write_bytes(b"!<arch>\ninvalid")
    check(direct, "bad.a", expected=1)
    print("External headers and import archives OK")
