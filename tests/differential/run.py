"""Compile identical sources and compare their result against independent expected values."""
import argparse,csv,os,subprocess as sp,tempfile,sys
from pathlib import Path
from cases import cases,source
root=Path(__file__).resolve().parents[2]
def run(*cmd):
    r=sp.run(cmd,cwd=root,stdout=sp.PIPE,stderr=sp.STDOUT,timeout=60)
    if r.returncode:
        raise RuntimeError(r.stdout.decode(errors='replace')[:1500] or f'{cmd[0]} failed ({r.returncode})')
    return r.stdout

def main():
    p=argparse.ArgumentParser()
    p.add_argument('--component',action='store_true')
    p.add_argument('--zig',type=Path,help='use Zig cc as Clang on Linux')
    p.add_argument('--seed',type=int,default=122)
    p.add_argument('--batch',type=int,help='one batch, starting at 1')
    p.add_argument('--only',choices=['gcc','clang','tge'])
    a=p.parse_args()
    refs={'gcc':[os.getenv('GCC','gcc')],'clang':[os.getenv('CLANG','clang')]}
    if a.zig:
        refs['clang']=[a.zig.resolve(),'cc','-target','x86_64-linux-gnu','-fno-sanitize=all']
    engines=[a.only] if a.only else ['gcc','clang','tge']
    data=list(cases(a.seed))
    groups=[data[i:i+32] for i in range(0,len(data),32)]
    if a.batch is not None and not 1<=a.batch<=len(groups):p.error('invalid batch')
    out=root/'build'/('diff'+('' if a.seed==122 else '-seed-'+str(a.seed))+('-component' if a.component else '-windows'))
    out.mkdir(parents=True,exist_ok=True)
    report=out/((a.only or 'all')+(f'-{a.batch}' if a.batch else '')+'.csv')
    print(report,flush=True)
    failures=total=0
    with tempfile.TemporaryDirectory() as d, report.open('w',newline='',encoding='utf-8-sig') as log:
        tmp=Path(d)
        writer=csv.writer(log)
        writer.writerow(['compiler','opt','batch','cases','result','detail'])
        for engine in engines:
            if engine=='tge' and a.component:
                run('gcc','-O0','-ffunction-sections','-Wl,--gc-sections','-Isrc/driver','tests/c23/component.c','-o',tmp/'driver')
                run('gcc','-c','tests/c23/host.c','-o',tmp/'host.o')
                print('TGE Win64 component',flush=True)
            else:
                cc=refs.get(engine,[root/'tge.exe'])
                print(run(*cc,'--version').decode(errors='replace').splitlines()[0],flush=True)
            for opt in ('-O0','-O2'):
                ok=0
                for i,batch in enumerate(groups,1):
                    if a.batch and i!=a.batch:continue
                    src=out/f'batch{i:03}.c'
                    src.write_text(source(batch),encoding='ascii')
                    exe=tmp/'run.exe'
                    status='PASS';detail=''
                    try:
                        if engine=='tge' and a.component:
                            asm=tmp/'run.S'
                            code=run(tmp/'driver',opt[-1],'direct',src)
                            if b'.text\n' not in code:raise RuntimeError('missing code')
                            asm.write_bytes(b'.text\n'+code.split(b'.text\n',1)[1])
                            run('gcc',tmp/'host.o',asm,'-o',exe)
                        elif engine=='tge':
                            run(*cc,'cc','-ffreestanding',opt,src,'-o',exe)
                        else:
                            obj=tmp/'ref.o'
                            run(*cc,'-std=c17',opt,'-ffp-contract=off','-c',src,'-o',obj)
                            run(*(['gcc'] if engine=='clang' and a.zig else cc),obj,'-o',exe)
                        rc=sp.run([exe],timeout=10).returncode
                        if rc==0:ok+=len(batch)
                        elif 1<=rc<=len(batch):
                            status='MISMATCH';detail=f'first {rc}: {batch[rc-1][0]}'
                        else:status='CRASH';detail=str(rc)
                    except (RuntimeError,sp.TimeoutExpired) as e:
                        status='ERROR';detail=str(e)
                    if status!='PASS':
                        failures+=1
                        print(engine,opt,i,status,detail[:180],flush=True)
                    writer.writerow([engine,opt,i,len(batch),status,detail]);log.flush()
                total+=ok
                print(engine,opt,ok,'passed in successful batches',flush=True)
    print(total,'checks in passed batches;',failures,'failed batches')
    return int(failures!=0)
if __name__=='__main__':sys.exit(main())
