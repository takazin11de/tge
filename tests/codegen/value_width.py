"""Exercise flags, shared predicates, copy propagation and integer widths."""
import os
from pathlib import Path
import struct
import subprocess
import tempfile

tool=Path('tge.exe').resolve()
runner=os.getenv('TGE_RUNNER')
source="""
volatile int calls;
int tick(int v){calls++;return v;}
int shared(int x,int y){
 int p=x<y;
 if(p)return tick(x)+p;
 return tick(y)-p;
}
int shortc(int x,int y){return !!(x&&tick(y)) || !x;}
int inverse(unsigned a,unsigned b){return !(a>=b)+2*!!(a>b)+4*!(a!=b);}
int fp(double a,double b){return !(a<b)+2*!(a>=b)+4*!!(a!=b);}
int *through(void *p){return (int *)(unsigned char *)p;}
long long narrow(unsigned x){return (signed char)(x&255u);}
unsigned long long bits(unsigned x){return (unsigned short)(x&65535u);}
long long wide(int x){return (long long)(x+1);}
int both(int x){return !!(x&1) + 2*!!(x&2);}
int rotate(int *x,int *y,int *z,int n){
 while(n--){int *a=x;x=y;y=z;z=a;}
 return 100*(*x)+10*(*y)+(*z);
}
int swap(int *x,void *y,int n){
 while(n--){void *a=x;x=y;y=a;}
 return 10*(*x)+*(int*)y;
}
int main(void){
 int n=-1;
 int a=1,b=2,c=3;
 if(swap(&a,&b,1)!=21||swap(&a,&b,2)!=12)return 10;
 if(rotate(&a,&b,&c,1)!=231||rotate(&a,&b,&c,5)!=312)return 9;
 if(*through(&n)!=-1||through(&n)!=&n)return 1;
 if(shared(-4,2)!=-3||shared(5,2)!=2||calls!=2)return 2;
 if(!shortc(0,4)||calls!=2||shortc(3,0)||!shortc(2,-1)||calls!=4)return 3;
 if(inverse(0,~0u)!=1||inverse(~0u,0)!=2||inverse(3,3)!=4)return 4;
 if(narrow(255)!=-1||narrow(128)!=-128||narrow(127)!=127)return 5;
 if(bits(~0u)!=65535ULL||wide(-2147483647)!=-2147483646LL)return 6;
 if(both(0)!=0||both(1)!=1||both(2)!=2||both(3)!=3)return 7;
 union {unsigned long long u; double d;} nan={0x7ff8000000000001ULL};
 if(fp(nan.d,0)!=7||fp(0,nan.d)!=7||fp(0,0)!=1)return 8;
 return 42;
}
"""
with tempfile.TemporaryDirectory() as folder:
    wd=Path(folder)
    def cc(*args):
        subprocess.run([tool,'cc',*args],cwd=wd,check=True,timeout=60)
    (wd/'test.c').write_text(source,encoding='ascii')
    exe=wd/'test.exe'
    for flags in [('-O0',),('-O2',),('-O2','-fno-compact-values'),
                  ('-O2','-fno-copy-coalescing'),('-O2','-fno-direct-register-code'),
                  ('-O2','-fno-graph-coloring'),('-O2','-flocal-register-allocation')]:
        cc(*flags,'test.c','-o',exe)
        rc=subprocess.run(([runner] if runner else [])+[exe],cwd=wd,timeout=30).returncode
        assert rc==42,(flags,rc)
    def code(flag):
        cc('-O2',flag,'-c','probe.c','-o','probe.o')
        obj=(wd/'probe.o').read_bytes()
        size,start=struct.unpack_from('<II',obj,36)
        assert obj[20:25]==b'.text' and size
        return obj[start:start+size]
    for probe in ['int f(int x){if(!x)return 7;return 5;}',
                  'int f(int x){return !!!!x;}',
                  'unsigned f(unsigned x){return (unsigned char)(x&127u);}',
                  'void sink(void*);void f(void){sink((void*)"abc");}']:
        (wd/'probe.c').write_text(probe,encoding='ascii')
        on,off=code('-fcompact-values'),code('-fno-compact-values')
        assert len(on)<len(off),(probe,on.hex(),off.hex())
print('Predicate fusion, shared flags, integer widths and pointer copies OK')
