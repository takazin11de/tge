import os,csv,sys,subprocess as sp,tempfile
from pathlib import Path
base=Path(__file__).resolve().parent
local='--component' in sys.argv
root=Path.cwd()
def call(*args):
    x=sp.run(args,stdout=sp.PIPE,stderr=sp.STDOUT,timeout=8)
    return x.returncode,x.stdout.decode('utf8','replace')
# These regressions must fail for the intended reason, not just emit any warning.
expected={}
for section, reason, names in [
    ('6.5','sizeof applied to function','arrayfunc funcptr functionsize deref'),
    ('6.7','incomplete member type','recursive union incomplete selfafter'),
    ('6.7','flexible array requires','flex flexunion notlast unnamed'),
    ('6.7','flexible array must be','tail comma'),
    ('6.10','misplaced ##','edge'),
    ('6.10','stringification requires','badstr')]:
    for name in names.split():
        expected[section+'-diag-'+name]=reason

def test(f,mode,opt,tmp):
    exe=tmp/'test.exe'
    if local:
        rc,msg=call(tmp/'component',opt,'direct' if mode=='run' else 'ir',f)
        head,_,asm=msg.partition('.text\n')
    else:
        rc,msg=call(root/'tge.exe','cc','-ffreestanding','-O'+opt,f,*(['-o',exe] if mode=='run' else ['-fsyntax-only']))
        head=msg
    detail=' '.join(head.replace(str(f),f.name).split())[:240]
    if rc not in (0,1):return 'ERROR',str(rc)+' '+detail
    if mode=='diag':
        reason=expected.get(f.stem)
        if reason and (rc!=1 or reason not in head):
            return ('WRONG_DIAG' if detail else 'SILENT'),detail
        return ('DIAG' if detail else 'SILENT'),detail
    if rc:return 'REJECT',detail
    if mode=='valid':return 'ACCEPT',detail
    if local:
        src=tmp/'asm.S'
        src.write_text('.text\n'+asm)
        r,s=call('gcc',tmp/'host.o',src,'-o',exe)
        if r:return 'HARNESS',s[:200]
    r,s=call(exe)
    return ('PASS' if r==42 else 'RESULT'),str(r)+' '+detail
def main():
    from collections import Counter
    counts=Counter()
    with tempfile.TemporaryDirectory() as d, (base/('component.csv' if local else 'windows.csv')).open('w',encoding='utf-8-sig',newline='') as out:
        if local:
            sp.run(['gcc','-c',base/'host.c','-o',Path(d)/'host.o'],check=True)
            os.environ['AUDIT_IR']=str(Path(d)/'test.ir')
            sp.run(['gcc','-O1','-ffunction-sections','-Wl,--gc-sections','-Isrc/driver',
                    base/'component.c','-o',Path(d)/'component'],check=True)
        w=csv.writer(out);w.writerow(['file','opt','status','detail'])
        cases=sorted((base/'cases').glob('*.c'))
        if len(cases)<296 or not (base/'cases/data.bin').is_file():
            raise RuntimeError('incomplete C23 test suite')
        for f in cases:
            mode=f.name.split('-')[1]
            for opt in ('02' if mode=='run' else '0'):
                try:status,detail=test(f,mode,opt,Path(d))
                except sp.TimeoutExpired:status,detail='TIMEOUT',''
                if f.stem in ('6.7-run-vla','6.7-run-vlaempty') and status=='REJECT' and 'automatic VLA objects not supported' in detail:
                    status='OPTIONAL'
                if f.stem=='6.10-diag-defined' and status=='SILENT':
                    status='INFO'
                if status not in ('PASS','ACCEPT','DIAG','OPTIONAL','INFO'):
                    print(f.name,'-O'+opt,status,detail,flush=True)
                counts[status]+=1
                w.writerow([f.name,opt,status,detail]);out.flush()
    print(counts)
    return int(any(k not in ('PASS','ACCEPT','DIAG','OPTIONAL','INFO') for k in counts))
if __name__=='__main__':sys.exit(main())
