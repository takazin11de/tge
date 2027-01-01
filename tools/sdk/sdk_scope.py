"""Group raw Windows SDK macro identifiers. Presence does not imply compatibility."""
from pathlib import Path
import csv,re
def scope(out,macros):
    groups={k:set() for k in 'commctrl wincrypt winbase oleauto winnt winuser d2d dwrite wincodec dxgi d3d dcomp'.split()}
    with (out/'sdk-macros.csv').open(encoding='utf-8-sig',newline='') as f:
        for row in csv.DictReader(f):
            name=re.split(r'[\\/]',row['file'].lower())[-1]
            if not name.endswith('.h'):continue
            for k in groups:
                if name==k+'.h' or (k.startswith('d') or k=='wincodec') and name.startswith(k):
                    groups[k].add(row['raw_identifier'])
                    break
    with (out/'sdk-scope.csv').open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['family','raw_macro_names','name_present','name_absent'])
        for k,v in groups.items():w.writerow([k,len(v),len(v&macros),len(v-macros)])
    with (out/'sdk-absent.csv').open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['family','unmatched_macro'])
        for k,v in groups.items():w.writerows((k,n) for n in sorted(v-macros))
