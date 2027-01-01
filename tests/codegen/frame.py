"""Frame elimination, Win64 stack arguments, saves and address selection."""
from pathlib import Path
import os,struct,subprocess,tempfile
from verify_unwind import inspect

tool=Path("tge.exe").resolve()
runner=os.getenv("TGE_RUNNER")
source="""
#include <stdarg.h>
struct Row {int a,b,c;};
int leaf(int x){return x+3;}
int add6(int a,int b,int c,int d,int e,int f){return a+b+c+d+e+f;}
int saved(int x,int y,int z,int w,int u,int v){
 int k=leaf(x);return add6(v,u,w,z,y,k)+x+y+z+w+u+v;
}
int last(int x,int y,int z,int w,int u){return u+leaf(x)+y+z+w;}
int va(int a,...){
 va_list v;va_start(v,a);
 for(int i=0;i<5;i++)a+=va_arg(v,int);
 va_end(v);return a;
}
long long ix(long long *p,int i){return p[i];}
int iy(int *p,int i){return p[i];}
int iz(short *p,int i){return p[i];}
unsigned short iu(unsigned short *p,int i){return p[i];}
int fields(struct Row*p){p[-1].b=13;p[1].c=17;return p[-1].b+p[1].c;}
int mixed(int *p,int i){return p[i+1]+p[i-1]+p[i];}
int range(int *p){p[-33]=5;p[32]=7;return p[-33]+p[32];}
int *at(int *p,int i){return p+i;}
int main(void){
 struct Row rows[3];int a[70];long long b[2]={-9,4294967297LL};
 short c[2]={-32768,123};unsigned short d[2]={65535,1};
 if(saved(1,2,3,4,5,6)!=45||last(1,2,3,4,5)!=18)return 1;
 if(va(1,2,3,4,5,6)!=21||fields(rows+1)!=30)return 2;
 if(range(a+33)!=12||a[0]!=5||a[65]!=7)return 3;
 a[1]=11;a[2]=-12;a[3]=13;
 if(iy(a+2,-1)!=11||mixed(a,2)!=12||at(a+2,-1)!=a+1)return 4;
 if(ix(b,1)!=4294967297LL||ix(b+1,-1)!=-9)return 5;
 if(iz(c+1,-1)!=-32768||iu(d,0)!=65535)return 6;
 return 42;
}
"""
with tempfile.TemporaryDirectory() as tmp:
    wd=Path(tmp)
    def run(*args):
        subprocess.run([tool,*args],cwd=wd,check=True,timeout=60)
    (wd/'case.c').write_text(source,encoding='ascii')
    for flags in [(),('-fno-compact-frames',),('-fno-fold-addresses',),
                  ('-fno-graph-coloring',),('-flocal-register-allocation',),
                  ('-fno-direct-register-code',)]:
        run('cc','-O2',*flags,'-c','case.c','-o','case.o')
        run('link','--gc-sections','case.o','-o','app.exe')
        exe=wd/'app.exe'
        stats=inspect(exe)
        if not flags:
            assert stats['pushes'] and stats['frameless']
        if '-fno-compact-frames' in flags:
            assert not stats['pushes'] and not stats['frameless']
        rc=subprocess.run(([runner] if runner else [])+[exe],cwd=wd,timeout=30).returncode
        assert rc==42,(flags,rc)
    def probe(src,*flags):
        (wd/'p.c').write_text(src,encoding='ascii')
        run('cc','-O2',*flags,'-c','p.c','-o','p.o')
        b=(wd/'p.o').read_bytes()
        n,p=struct.unpack_from('<II',b,36)
        return b[p:p+n]
    for src,flag in [('int f(int x){return x+1;}','-fno-compact-frames'),
                     ('int f(int *p,int i){return p[i];}','-fno-fold-addresses'),
                     ('int f(int *p){return p[-2];}','-fno-fold-addresses')]:
        a,b=probe(src),probe(src,flag)
        assert len(a)<len(b),(src,a.hex(),b.hex())
print('Win64 frame depth, stack arguments and folded addresses OK')
