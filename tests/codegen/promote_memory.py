"""Inspect SSA and execute loops, critical edges, cycles and serialized IR."""
import os, re, subprocess, sys, tempfile
from pathlib import Path

tool=Path(sys.argv[1] if len(sys.argv)>1 else 'tge.exe').resolve()
runner=[os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
src="""
int rotate(int n){
 int x=1,y=2,z=3;
 while(n--){int a=x;x=y;y=z;z=a;}
 return 100*x+10*y+z;
}
int sum(int n){int s=0;for(int i=0;i<n;i++)s+=i;return s;}
int many(int c){
 int x=11;
 if(c==1){x=12;goto done;}
 if(c==2){x=13;goto done;}
 if(c==3){x=14;goto done;}
 if(c==4)x=15;
 done:return x+x;
}
int cross(int a,int b){
 int x=1;
 if(a)goto other;
 start:x+=3;if(--b<=0)return x;
 other:x*=2;if(--b>0)goto start;
 return x;
}
int nested(int n){
 int s=0;
 for(int i=0;i<n;i++){
  if(i==2)continue;
  for(int j=0;j<=i;j++){
   if(j==3)break;
   s+=i+j;
  }
 }
 return s;
}
double pairloop(double a,double b,int n){
 while(n--){double t=a;a=b;b=t+1.0;}return a*10.0+b;
}
int ptrloop(int *p,int n){int s=0;while(n--){s+=*p;p++;}return s;}
int guarded(int a){int x=2;if(a)x+=5;return x;}
int touch(int *p){return ++*p;}
int escape(int n){int x=0;while(n--)touch(&x);return x;}
int observe(int n){volatile int x=0;while(n--)x++;return x;}
int main(void){
 if(rotate(0)!=123||rotate(1)!=231||rotate(5)!=312)return 1;
 if(sum(0)!=0||sum(10)!=45)return 2;
 for(int i=0;i<=4;i++)if(many(i)!=22+2*i)return 3;
 if(cross(0,4)!=22||cross(1,3)!=10)return 4;
 if(nested(6)!=48)return 5;
 if(pairloop(2.0,5.0,3)!=64.0)return 6;
 int values[4]={1,2,3,4};
 if(ptrloop(values,4)!=10||guarded(0)!=2||guarded(1)!=7)return 7;
 if(escape(8)!=8||observe(9)!=9)return 8;
 return 42;
}
"""
def run(*args):
    r=subprocess.run([tool,*args],cwd=work,capture_output=True,timeout=90)
    if r.returncode:raise RuntimeError((args,r.returncode,r.stdout,r.stderr))
    return r.stdout.decode(errors='replace')

def check(mode):
    if runner or os.name=='nt':
        rc=subprocess.run(runner+[work/'app.exe'],cwd=work,timeout=30).returncode
        assert rc==42,(mode,rc)

with tempfile.TemporaryDirectory() as d:
    work=Path(d)
    (work/'case.c').write_text(src,encoding='ascii')
    for flag in ('-fno-mem2reg','-fmem2reg','-flocal-register-allocation','-fno-graph-coloring'):
        ir=run('cc','-O2',flag,'-ir','case.c','-o','app.exe')
        check(flag)
        blocks=dict(re.findall(r'(?m)^(\w+):\r?\n((?: [^\n]*\n)*)',ir))
        if flag=='-fno-mem2reg':
            assert ' = load ' in blocks['sum']
            continue
        for name in ('rotate','sum','many','cross','nested','pairloop','guarded'):
            assert ' = load ' not in blocks[name] and ' = store ' not in blocks[name],blocks[name]
        assert ' = phi ' in blocks['rotate']
        assert re.search(r' = phi %0 %0 \[[3-9]\]',blocks['many']),blocks['many']
        assert ' = load ' in blocks['observe'] and ' = store ' in blocks['observe']
        assert ' = load ' in blocks['escape']
        assert ' = phi ' in blocks['ptrloop'] and ' = load ' in blocks['ptrloop']
    for front,back in (('-O0','-O2'),('-O2','-O0'),('-O2','-O2')):
        run('cfront',front,'case.c','-o','case.ir')
        run('genobj',back,'case.ir','-o','case.o')
        run('link','--gc-sections','case.o','-o','app.exe')
        check((front,back))
print('SSA loops, parallel copies, multiple entries, escapes and staged IR OK')
