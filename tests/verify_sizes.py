"""Exercise all small aggregate sizes plus page boundaries on Windows."""
import pathlib
import subprocess
import tempfile

compiler = pathlib.Path(__file__).resolve().parents[1] / "tge.exe"
sizes = [*range(1, 65), 127, 128, 129, 255, 256, 257, 4095, 4096, 4097]
source = """
typedef struct { unsigned char bytes[SIZE]; } Blob;
typedef struct { unsigned char left; Blob v; unsigned char right; } Guard;
Blob transform(Blob a, Blob b) {
    for (int i = 0; i < SIZE; ++i) {
        a.bytes[i] += 1;
        if (a.bytes[i] == b.bytes[i]) a.bytes[i] = 0;
    }
    return a;
}
int main(void) {
    Guard x, y;
    x.left = 71;
    x.right = 72;
    y.left = 73;
    y.right = 74;
    for (int i = 0; i < SIZE; ++i) x.v.bytes[i] = i * 13 + 5;
    y.v = transform(x.v, x.v);
    if (x.left != 71 || x.right != 72 || y.left != 73 || y.right != 74) return 1;
    for (int i = 0; i < SIZE; ++i) {
        if (x.v.bytes[i] != (unsigned char)(i * 13 + 5)) return 2;
        if (y.v.bytes[i] != (unsigned char)(i * 13 + 6)) return 3;
    }
    return 0;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    path = pathlib.Path(tmp)
    for size in sizes:
        (path/"size.c").write_text(source.replace("SIZE", str(size)), encoding="ascii")
        exe = path / f"size{size}.exe"
        subprocess.run([compiler,'cc', "size.c", "-o", exe.name], cwd=tmp, check=True)
        subprocess.run([exe], cwd=tmp, check=True)
print(f"{len(sizes)} sizes passed")
