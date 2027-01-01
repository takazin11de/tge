"""Check PE exception tables against the emitted AMD64 prologue instructions."""
import sys
import struct
import pathlib


def inspect(path):
    b = pathlib.Path(path).read_bytes()

    def read(at, fmt="I"):
        return struct.unpack_from("<"+fmt, b, at)

    def raw(r):
        return r-4096+512

    pe, = read(60)
    table, size = read(pe+24+136, "II")
    assert size > 0 and size % 12 == 0
    last = 4096
    totals = dict(gp=0, simd=0, far=0, pushes=0, frameless=0)

    for i in range(0, size, 12):
        start, end, info = read(raw(table)+i, "III")
        assert last <= start < end <= info < table and info % 4 == 0
        last = end
        version, length, slots, reg = read(raw(info), "4B")
        assert version == 1 and reg == 0 and 0 <= length < end-start and bool(length)==bool(slots)
        assert raw(info)+4+((slots+1)//2)*4 <= raw(table)
        k = 0
        previous = length
        saves = []
        frame = None
        pushed = []
        if not slots:
            totals["frameless"] += 1
        while k < slots:
            codeoff, kind = read(raw(info)+4+2*k, "2B")
            op, reg = kind % 16, kind // 16
            assert 0 < codeoff <= previous and (op == 0 or (frame is None and not pushed))
            previous = codeoff
            pc = raw(start)+codeoff
            k += 1
            if op == 0:
                assert reg in (3,5,6,7,12,13,14,15) and reg not in pushed
                assert not any(not simd and old == reg for simd,old,_,_ in saves)
                ins = (bytes([0x41]) if reg >= 8 else b"") + bytes([0x50+(reg&7)])
                assert b[pc-len(ins):pc] == ins
                pushed.append(reg)
                totals["gp"] += 1
                totals["pushes"] += 1
                continue
            if op == 2:
                frame = 8*(reg+1)
            elif op == 1:
                assert reg in (0, 1) and k+(2 if reg else 1) <= slots
                frame = read(raw(info)+4+2*k, "I" if reg else "H")[0]
                if not reg:
                    frame *= 8
                k += 2 if reg else 1
            else:
                assert op in (4, 5, 8, 9)
                simd, far = op >= 8, op % 2
                scale = 16 if simd else 8
                assert reg >= 6 if simd else reg in (3, 5, 6, 7, 12, 13, 14, 15)
                assert k+(2 if far else 1) <= slots
                offset = read(raw(info)+4+2*k, "I" if far else "H")[0]
                if not far:
                    offset *= scale
                k += 2 if far else 1
                assert offset % scale == 0
                # Match the exact MOV [RSP+disp],reg or MOVDQU store.
                prefix = (b"\xf3" + (b"\x44" if reg >= 8 else b"") + b"\x0f\x7f"
                          if simd else bytes([0x4c if reg >= 8 else 0x48, 0x89]))
                mod = (reg & 7)*8+4
                forms = [prefix+bytes([0x80+mod, 0x24])+struct.pack("<I", offset)]
                if offset <= 127:
                    forms.append(prefix+bytes([0x40+mod, 0x24, offset]))
                if offset == 0:
                    forms.append(prefix+bytes([mod, 0x24]))
                assert any(b[pc-len(form):pc] == form for form in forms), (path, reg, offset)
                assert not any(simd == old[0] and reg == old[1] for old in saves)
                saves.append((simd, reg, offset, scale))
                totals["simd" if simd else "gp"] += 1
                totals["far"] += far
                continue
            assert frame and frame % 8 == 0 and frame <= 960000
            if b[pc-4:pc-1] == bytes.fromhex("4883ec"):
                assert b[pc-1] == frame and frame <= 127
            else:
                assert b[pc-7:pc-4] == bytes.fromhex("4881ec")
                assert read(pc-4)[0] == frame
            if frame >= 4096:
                assert read(raw(start)+4)[0] == frame//4096
        frame = frame or 0
        depth = frame + 8*len(pushed)
        assert (depth % 16 == 8 if slots else depth == 0) and depth <= 960000
        areas = sorted((off, off+scale) for _, _, off, scale in saves)
        assert all(0 <= lo < hi <= frame for lo, hi in areas)
        assert all(a[1] <= c[0] for a, c in zip(areas, areas[1:]))

    print(path, size//12, "entries OK", totals)
    return totals


if __name__ == "__main__":
    for filename in sys.argv[1:]:
        inspect(filename)
