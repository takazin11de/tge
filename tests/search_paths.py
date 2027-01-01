"""Find the bundled headers and libraries when invoked through PATH."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile

tool = Path(sys.argv[1] if len(sys.argv) > 1 else "tge.exe").resolve()
runner = [os.environ["TGE_RUNNER"]] if os.environ.get("TGE_RUNNER") else []
env = dict(os.environ, PATH=str(tool.parent) + os.pathsep + os.environ["PATH"])
with tempfile.TemporaryDirectory(prefix="tge working directory ") as temp:
    cwd = Path(temp)
    (cwd / "main.c").write_text(
        '#include <stdio.h>\n#include <stdbit.h>\n'
        'int main(void){ printf("%d\\n", 42); return stdc_count_ones(7u)==3?42:1; }\n',
        encoding="ascii")
    def run(*args):
        # No explicit -I or -L. The working directory has no include/lib.
        # On Windows the executable is resolved through PATH by the OS.
        cmd = [tool.name, *args]
        if os.name == "nt":
            cmd = ["cmd.exe", "/d", "/c", *cmd]
        subprocess.run(cmd, cwd=cwd, env=env,
                       check=True, timeout=60)
    run("cprep", "main.c", "-o", "main.i")
    run("cfront", "main.c", "-o", "main.ir")
    run("cc", "-O2", "main.c", "-o", "direct.exe")
    run("cc", "-O2", "-c", "main.c", "-o", "main.o")
    run("link", "main.o", "-o", "linked.exe")
    for name in ("direct.exe", "linked.exe"):
        r = subprocess.run(runner + [str(cwd / name)], cwd=cwd,
                           capture_output=True, timeout=60)
        assert r.returncode == 42 and r.stdout.strip() == b"42", r
print("PATH invocation and bundled include/lib search OK")
