"""Rebuild TGE's AMD64 COFF short-import archives from one symbol per line."""
from pathlib import Path
from pe import archive

root=Path(__file__).resolve().parents[1]
(root/'lib').mkdir(exist_ok=True)
for path in (root/'tools/exports').glob('*.txt'):
    names=path.read_text(encoding='ascii').split()
    entries={s:(0,False) for s in names}
    (root/'lib'/('lib'+path.stem+'.a')).write_bytes(archive(path.stem+'.dll',entries))
