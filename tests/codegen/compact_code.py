"""Check shared returns, high halves, argument homes, and address copies."""
from pathlib import Path
import os
import subprocess
import tempfile
from verify_unwind import inspect

tool = Path('tge.exe').resolve()
runner = os.environ.get('TGE_RUNNER')
source = """
#include <stdarg.h>
volatile int side;
int touch(int x){side++; return x;}
int choose(int x,int y,int z,int w){
 int v=touch(x);
 if(v<0)return y;
 if(v==0)return z;
 if(v==1)return w;
 if(v==2)return x+y;
 return x+y+z+w;
}
double pick(int x,double a,double b){
 if(x<0)return a;
 if(x==0)return b;
 return a+b;
}
int sum(int n,...){
 va_list v;va_start(v,n);int s=0;
 while(n--)s+=va_arg(v,int);
 va_end(v);return s;
}
long long mixed(int x){
 int v=touch(x);
 if(v==5)return v+1;
 return (long long)v;
}
unsigned long long high(unsigned x){return (unsigned long long)(x+1);}
int first(const char *s){return *s;}
int main(void){
 touch(-9);
 if(choose(-1,2,3,4)!=2||choose(0,2,3,4)!=3||choose(1,2,3,4)!=4)return 1;
 if(choose(2,2,3,4)!=4||choose(3,2,3,4)!=12||side!=6)return 2;
 if(mixed(-17)!=-17LL||mixed(5)!=6||high(0xfffffffeu)!=4294967295ULL)return 3;
 if(pick(-1,1.5,2.5)!=1.5||pick(0,1.5,2.5)!=2.5||pick(2,1.5,2.5)!=4)return 4;
 if(sum(5,2,4,6,8,10)!=30||first("test")!='t')return 5;
 return 42;
}
"""
with tempfile.TemporaryDirectory() as folder:
    wd = Path(folder)
    (wd/'test.c').write_text(source,encoding='ascii')
    exe = wd/'case.exe'
    for flags in [('-O0',),('-O1',),('-O2',),('-O2','-fno-compact-code')]:
        subprocess.run([tool,'cc',*flags,'test.c','-o',exe],cwd=wd,check=True,timeout=60)
        inspect(exe)
        result=subprocess.run(([runner] if runner else [])+[exe],cwd=wd,timeout=30)
        assert result.returncode==42,(flags,result.returncode)
print('Shared returns, extension, GP copies and variadic homes OK')
