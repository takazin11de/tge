"""Refresh the SDK backlog using sdk26100.py output, retaining all original keys."""
from pathlib import Path
from collections import Counter
import csv

root = Path(__file__).resolve().parents[2]
folder = root/'build/sdk26100'
def read(path):
    with path.open(encoding='utf-8-sig',newline='') as f:
        yield from csv.DictReader(f)

def key(row):
    return row['header'],row['category'],row['identifier']

def main():
    baseline = list(read(root/'tools/sdk/audit/sdk_review.csv'))
    if len(set(map(key,baseline))) != 5312 or len(baseline)!=5312:
        raise ValueError('Invalid SDK baseline')
    current = {key(r):r['status'] for r in read(folder/'public-names.csv')}
    headers = {r['header'].lower() for r in baseline}
    sdk = set()
    for r in read(folder/'sdk-macros.csv'):
        h = r['file'].replace('\\','/').split('/')[-1].lower()
        if h in headers:
            sdk.add((h,r['raw_identifier']))
    exports = {name:p.stem for p in (root/'tools/exports').glob('*.txt')
               if p.stem!='ucrtbase' for name in p.read_text().split()}
    kinds = {'Structures':'record','Enumerations':'enum','Callback functions':'callback'}
    for r in baseline:
        h,c,n = key(r)
        macro = (h.lower(),n) in sdk
        kind = kinds.get(c,'macro' if macro else 'function_candidate')
        present = current[key(r)]=='name_present'
        r['sdk_26100_macro_same_header'] = int(macro)
        r['dll'] = exports.get(n,'')
        r['status'] = 'added_'+('import' if r['dll'] else kind) if present else 'pending_'+kind
    with (folder/'sdk_review.csv').open('w',encoding='utf-8-sig',newline='') as f:
        w = csv.DictWriter(f,fieldnames=list(baseline[0]))
        w.writeheader()
        w.writerows(baseline)
    print(Counter(r['status'] for r in baseline))

if __name__=='__main__':
    main()
