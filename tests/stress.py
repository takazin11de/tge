"""Run with Python 3 from the project root after building tge.exe."""
import os, sys, subprocess, tempfile, random
from pathlib import Path
cc = sys.argv[1:] or [str(Path('tge.exe').resolve())]
with tempfile.TemporaryDirectory(dir='.') as d:
    path=Path(d)/'input.c'
    exe=Path(d)/'test.exe'
    def compile_case(code,expected):
        path.write_text(code,encoding='utf8')
        p=subprocess.run(cc+['cc']+[str(path),'-o',str(exe)],capture_output=True,timeout=60)
        if p.returncode!=expected:
            raise RuntimeError((code[:90],p.returncode,p.stdout[:200],p.stderr[:200]))
    for left,right in [('(',')'),('!',''),('sizeof(',')')]:
        compile_case('int main(void){return '+left*1200+'1'+right*1200+';}',1)
    compile_case('int main(void){'+'{'*1000+'return 42;'+'}'*1000+'}',1)
    compile_case('int x'+'[1]'*2000+';int main(void){return 42;}',1)
    compile_case(''.join('int f%d(void){return %d;}\n'%(i,i) for i in range(4100))+'int main(void){return f42();}',0)
    print('nesting and 4101 functions OK')
    rng=random.Random(1818)
    ops=['+','-','*','/','%','&','|','^','<<','>>']
    for width,t in [(32,'unsigned'),(64,'unsigned long long')]:
        ex=[]
        for i in range(500):
            a=rng.getrandbits(width)
            op=ops[i%len(ops)]
            b=rng.randrange(width) if op in ['<<','>>'] else rng.getrandbits(width) or 1
            v=eval(f'{a} {op if op!="/" else "//"} {b}')%2**width
            ex.append(f'x={a}ULL;y={b}ULL;if((x {op} y)!={v}ULL)return {i%30+1};')
        compile_case('int main(void){'+t+' x,y;\n'+'\n'.join(ex)+'return 42;}',0)
        cmd=[os.environ['TGE_RUNNER']] if 'TGE_RUNNER' in os.environ else []
        status=subprocess.run(cmd+[str(exe.resolve())],timeout=10).returncode
        if status!=42: raise RuntimeError((width,status))
        print(width,'bits: 500 integer checks OK')
