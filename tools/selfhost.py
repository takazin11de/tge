"""Build two independent Windows distributions from a local seed."""
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def run(directory, *args):
    subprocess.run(args, cwd=directory, check=True, timeout=300)


def build(directory, compiler, sources):
    print(f"Building {directory.name} with {compiler}", flush=True)
    directory.mkdir()
    for name in ("include", "lib", "runtime", "src"):
        shutil.copytree(ROOT / name, directory / name,
                        ignore=shutil.ignore_patterns("*.o", "*.obj", "libtgecrt.a"))
    cc = (compiler, "cc", "-Iinclude", "-Llib")
    objects = []
    for source in sources:
        obj = Path(source).with_suffix(".o").as_posix()
        run(directory, *cc, "-ffreestanding", "-O0", "-c", source, "-o", obj)
        objects.append(obj)
    run(directory, compiler, "archive", "-o", "lib/libtgecrt.a", *objects)
    run(directory, *cc, "-fhosted", "-O2", "--gc-sections", "-mstack-reserve=16777216", "src/driver/self.c", "-o", "tge.exe")
    exe = directory / "tge.exe"
    with exe.open("rb") as stream:
        stream.seek(60)
        header = struct.unpack("<I", stream.read(4))[0]
        stream.seek(header + 24 + 72)
        reserve = struct.unpack("<Q", stream.read(8))[0]
    if reserve != 16777216:
        raise SystemExit(f"{exe}: unexpected PE stack reserve {reserve}")
    run(directory, exe, "--version")


def compare(left, right, name):
    a, b = [(path / name).read_bytes() for path in (left, right)]
    for stage, data in zip((left, right), (a, b)):
        print(stage.name, name, len(data), hashlib.sha256(data).hexdigest(), flush=True)
    if not a or a != b:
        offset = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y),
                      min(len(a), len(b)))
        raise SystemExit(f"{name} mismatch at offset 0x{offset:x}")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--verify", action="store_true")
    parser.add_argument("sources", nargs="+")
    args = parser.parse_args()
    (ROOT / "build").mkdir(exist_ok=True)
    work = Path(tempfile.mkdtemp(prefix="selfhost-", dir=ROOT / "build"))
    print("Self-host directory:", work, flush=True)
    second, third = work / "stage2", work / "stage3"
    build(second, ROOT / "tge.exe", args.sources)
    build(third, second / "tge.exe", args.sources)
    for name in ("tge.exe", "lib/libtgecrt.a"):
        compare(second, third, name)
    print("Stage 2 and 3 are byte-identical.", flush=True)
    if args.verify:
        for name in ("tests", "examples", "tools", "docs"):
            shutil.copytree(ROOT / name, third / name)
        for name in ("Makefile", "README.md", "CONTRIBUTING.md"):
            shutil.copy2(ROOT / name, third)
        env = dict(os.environ, PATH=str(third) + os.pathsep + os.environ["PATH"])
        result = subprocess.run(["cmd.exe", "/d", "/c", r"tests\verify.cmd"],
                       cwd=third, env=env)
        if result.returncode:
            raise SystemExit(f"Stage 3 verification failed in {third} (exit {result.returncode})")


if __name__ == "__main__":
    main()
