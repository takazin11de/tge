"""Focused C23 translation tests. Each case must succeed or issue a diagnostic."""
from pathlib import Path
import os
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
cases=[]
def group(section, valid, invalid):
    for expect, tests in [(0,valid),(1,invalid)]:
        for key,code in tests.items():
            cases.append((section,key,expect,code))

group('6.3', {
    'enum unary plus':'enum E: unsigned char {A}; static_assert(_Generic(+(enum E)1,int:1,default:0));',
    'enum short':'enum E: short {A}; static_assert(sizeof(+(enum E)1)==sizeof(int));',
    'unsigned short promotion':'static_assert(_Generic(+(unsigned short)65535,int:1,default:0));',
    'bool promotion':'static_assert(_Generic(+true,int:1,default:0));',
    'bit precise promotion':'static_assert(_Generic(+(unsigned _BitInt(7))1,unsigned _BitInt(7):1,default:0));',
    'unsigned field':'struct B {unsigned b:9;}; static_assert(_Generic(+((struct B*)0)->b,int:1,default:0));',
    'LLP64 same precision':'static_assert(_Generic(1u+1L,unsigned long:1,default:0));',
    'wider signed':'static_assert(_Generic(1u+1LL,long long:1,default:0));',
    'shift result':'static_assert(_Generic((short)1<<2ULL,int:1,default:0));',
    'conditional promotions':'static_assert(_Generic(1?(short)2:(short)3,int:1,default:0));',
    'float rank':'static_assert(_Generic(1.0f+2,float:1,default:0));',
    'unsigned conversion':'static_assert((unsigned char)-1==255);',
    'bool conversion':'static_assert((bool)256 && !(bool)0);',
    'negative signed unsigned':'static_assert(!(-1<1u));',
}, {
    'pointer float':'int *v=(int*)1.5;',
    'pointer integer':'int *v=7;',
    'discard const':'const int v=1; int *p=&v;',
    'bad shift':'int v=1<<1.0;',
    'float remainder':'int v=2.0%2;',
})
group('6.6/6.7',{
    'braced string':'char text[]={"ab",}; static_assert(sizeof(text)==3);',
    'braced exact':'char text[2]={"ab"};',
    'braced wide':'unsigned short a[]={u"AB"}; static_assert(sizeof(a)==6);',
    'pointer string list':'char *v[]={"ab","cd"}; static_assert(sizeof(v)==16);',
    'designated':'int v[]={[4]=2,3}; static_assert(sizeof(v)==24);',
    'empty initializer':'int v={};',
    'unevaluated comma':'static_assert(1 || (1,0));',
    'unevaluated division':'static_assert(0 ? 1/0 : 1);',
    'float operand':'static_assert((int)1.5==1);',
    'static address':'int a[4]; int *p=&a[3];',
    'forward tag':'struct F; struct F {int x;};',
    'anonymous enum':'enum {A=42}; static_assert(A==42);',
    'zero alignment':'alignas(0) int a;',
    'compatible typedef':'typedef int T; typedef int T;',
}, {
    'empty declaration':'int;',
    'typedef empty':'typedef int;',
    'zero alignment typedef':'alignas(0) typedef int T;',
    'zero alignment function':'alignas(0) int f(void);',
    'weak alignment':'alignas(1) int a;',
    'static comma':'static int a=(1,2);',
    'assert comma':'static_assert((1,2));',
    'signed overflow':'static_assert(2147483647+1);',
    'excess initializer':'int a[2]={1,2,3};',
    'too long string':'char a[1]={"ab"};',
    'duplicate init':'int a=2; int a=3;',
    'inexact constexpr':'constexpr int n=1.5;',
    'object in static':'int a=1; static int b=a;',
    'constexpr missing':'constexpr int z;',
    'conflicting type':'extern int x; extern long x;',
})
group('6.10',{
    'conditional identifiers':'#if !true || false || unknown || int\n#error value\n#endif',
    'defined':'#define N 1\n#if !defined(N) || !defined N\n#error value\n#endif',
    'elifdef':'#define N 2\n#if 0\n#error wrong\n#elifdef N\n#else\n#error wrong\n#endif',
    'identical replacement':'#define F(x) x + 1\n#define F(x) x   +  1\nstatic_assert(F(2)==3);',
    'redefine after undef':'#define N 1\n#undef N\n#define N 2\nstatic_assert(N==2);',
    'concat':'#define CAT(a,b) a ## b\nstatic_assert(CAT(4,2)==42);',
    'va opt':'#define ADD(a,...) a __VA_OPT__(+ __VA_ARGS__)\nstatic_assert(ADD(2)==2 && ADD(2,3)==5);',
    'skipped division':'#if 0 && 1/0\n#error wrong\n#endif',
    'wide evaluation':'#if (1U<<40)==0\n#error width\n#endif',
}, {
    'comma':'#if (1,1)\n#endif',
    'floating':'#if 1.5\n#endif',
    'cast':'#if (int)1\n#endif',
    'different replacement':'#define N 1\n#define N 2',
    'different parameter':'#define F(a) a\n#define F(b) b',
    'invalid stringify':'#define F(a) # b',
    'invalid variadic':'#define F(a) __VA_ARGS__',
    'ifdef trailing':'#ifdef N bad\n#endif',
    'endif trailing':'#if 1\n#endif bad',
    'else trailing':'#if 1\n#else bad\n#endif',
    'undef trailing':'#undef N bad',
    'unterminated':'#if 1',
})

def run(cc):
    with tempfile.TemporaryDirectory() as d:
        src=Path(d)/'case.c'
        exe=src.with_suffix('.exe')
        for section,key,expected,code in cases:
            src.write_text(code+'\nint main(void){return 0;}\n',encoding='ascii')
            proc=subprocess.run([str(cc),'cc',str(src),'-o',str(exe)],capture_output=True,timeout=12)
            yield [section,key,expected,proc.returncode,(proc.stdout+proc.stderr).decode(errors='replace')[:200]]

if __name__=='__main__':
    results=list(run(root/'tge.exe'))
    bad=[r for r in results if r[2]!=r[3]]
    for item in bad:
        print(item)
    print(len(results)-len(bad),'of',len(results),'C23 checks passed')
    if bad:
        sys.exit(1)
    runner=os.environ.get('TGE_RUNNER')
    if os.name=='nt' or runner:
        with tempfile.TemporaryDirectory() as folder:
            exe=Path(folder)/'conversions.exe'
            subprocess.run([str(root/'tge.exe'),'cc',str(root/'tests/conversions.c'),'-o',str(exe)],check=True)
            subprocess.run(([runner] if runner else [])+[str(exe)],check=True,timeout=15)
            print('Runtime conversions and initializers OK')
