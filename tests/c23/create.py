from pathlib import Path
def case(name,code,mode='run'):
    Path('cases/'+section+'-'+mode+'-'+name+'.c').write_text(code+'\n',encoding='utf8')
def checks(text):
    for line in text.strip().splitlines():
        name,expr=line.split(' ',1)
        if name.startswith('!'):
            case(name[1:],expr,'diag')
        elif name.startswith('+'):
            case(name[1:],expr,'valid')
        else:
            *prefix,expr=expr.split('@')
            pre,sep,body=''.join(prefix).partition('|')
            if not sep:body,pre=pre,''
            case(name,pre+'\nint main(void){'+body+'return ('+expr+')?42:1;}')
section='5'
checks("""
version __STDC_VERSION__==202311L
std __STDC__==1
hosted __STDC_HOSTED__==0
boolsize sizeof(bool)>=1
""")
case('splice','int main(void){retu\\\nrn 42;}')
section='6.2'
checks("""
scope int x=1;{int x=2;x++;}@x==1
link int a=42;|extern int a;@a==42
namespace struct A{int A;};int A=2;struct A a={4};@a.A+A==6
static int f(void){static int i;return ++i;}|int x=f();@x==1&&f()==2
repr ~0==-1
composite extern int a[];int a[4];|@sizeof a==4*sizeof(int)
align alignas(16) int x;@((unsigned long long)&x%16)==0
!conflict extern int i;extern float i;
!storage static int i;static double i;
!tag struct A;union A;
""")
section='6.3'
checks("""
bool (bool)0.1&&!(bool)nullptr
promo _Generic(+(unsigned char)3,int:1,default:0)
usual (-1<1U)==0
unsigned (unsigned char)-1==255
float (int)-3.75==-3
decay int a[2];@_Generic(a,int*:1,default:0)
voidptr int i;void *v=&i;int *p=v;@p==&i
null void *p=nullptr;@p==0
bitpromo _Generic(+(_BitInt(5))1,_BitInt(5):1,default:0)
nullptrtype _Generic(nullptr,typeof(nullptr):1,default:0)
!nullptrint int i=nullptr;
!pointer void f(void){int *p;double *q;p=q;}
!discard void f(const int *p){int *q=p;}
""")
section='6.4'
checks(r"""
binary 0B10'10==10
digit 1'234'567==1234567
hex 0x1.8p+2==6
wb _Generic(3wb,_BitInt(3):1,default:0)
uwb _Generic(7uwb,unsigned _BitInt(3):1,default:0)
utf8char _Generic(u8'a',unsigned char:1,default:0)
utf8str _Generic(&u8"a"[0],unsigned char*:1,default:0)
concat sizeof("A" "B")==3
unicode int α=42;@α==42
ucn int \u03B1=42;@α==42
digraph int a<:2:>=<%1,2%>;@a<:1:> ==2
comment int/**/a=42;@a==42
!keyword int true;
!digit int x=1''2;
!binary int x=0b102;
!octal int x=08;
!string char *s="bad;
""")
section='6.5'
checks("""
generic int x=0;@_Generic(x++,int:1,default:0)&&x==0
compound ((int[]){1,42})[1]==42
staticliteral int *p=&(static int){42};@*p==42
post int x=1;int y=x++;@y==1&&x==2
size int x=0;@sizeof(x++)==sizeof(int)&&x==0
align alignof(char)==1
cast (unsigned char)257==1
div volatile int x=-17;@x/5==-3&&x%5==-2
ptrdiff int a[5];@&a[4]-a==4
shift (1u<<31)>>31==1
rel 1<2&&2<=2&&4>=3&&4>3
eq nullptr==nullptr
bit ((3&5)|(6^3))==5
and int i=0;@!(0&&++i)&&i==0
or int i=0;@(1||++i)&&i==0
conditional int i=0;@(true?42:++i)==42&&i==0
assign int a[2]={1,2},i=0;a[i++]+=2;@i==1&&a[0]==3
comma int x;@(x=1,x+1)==2
!gen int i=_Generic(1,int:1,signed int:2);
!nomatch int i=_Generic(1,float:1);
!lvalue void f(void){1=2;}
!increment void f(void){++1;}
!voidsize int i=sizeof(void);
!functionsize void f(void);int i=sizeof f;
!incomplete struct S;int i=sizeof(struct S);
!address void f(void){int *p=&42;}
!bitfield struct S{int x:2;};void f(struct S s){int *p=&s.x;}
!mul double f(double x){return x%2;}
!shift int i=1.0<<2;
!add void f(int *p){p+p;}
!sub void f(int *p,double *q){p-q;}
!call void f(void){int i;i();}
!arity int f();int g(void){return f(1);}
!member struct S{int x;};int f(struct S s){return s.y;}
!const void f(void){const int x=1;x=2;}
!array void f(void){int x[2],y[2];x=y;}
!cond void f(int *p,double *q){1?p:q;}
""")
section='6.6'
checks("""
constexpr constexpr int k=6;static_assert(k*7==42);|@k==6
ice enum{K=1?42:1/0};|@K==42
!assert static_assert(false);
!nonice int x;static_assert(x);
!enum int x;enum E{Y=x};
""")
section='6.7'
checks("""
auto auto x=42;@_Generic(x,int:1,default:0)
typeof int i=1;typeof(i++) x=42;@x==42&&i==1
unqual const int i=0;typeof_unqual(i) x=1;x++;@x==2
enum enum E:unsigned char{A=255};|@sizeof(enum E)==1&&A==255
forward enum E:unsigned short;enum E:unsigned short{A=5};|@sizeof(enum E)==2
wide enum E{A=2147483647,B};|@B==2147483648ULL
empty int a[3]={};@a[0]==0&&a[2]==0
designated int a[]={[3]=42};@a[0]==0&&a[3]==42
anonymous struct S{union{int x;int y;};};struct S s={.y=42};@s.y==42
flex struct S{int n;char a[];};|@sizeof(struct S)>=sizeof(int)
vla int n=3;int a[n];@sizeof a==3*sizeof(int)
vlaempty int n=3;int a[n]={};@a[2]==0
bits unsigned _BitInt(5) x=31;x++;@x==0
bitfield struct S{unsigned a:3,b:4;};struct S s={7,9};@s.a==7&&s.b==9
atomic _Atomic(int) i=41;i++;@i==42
complex double _Complex c=3.0;@c*c==9.0
restrict int i=42;int *restrict p=&i;@*p==42
typedef typedef int T;typedef int T;T i=42;@i==42
+tls thread_local int i;
+attributes [[maybe_unused]] static int x;[[nodiscard]] int f(void){return 42;}
+deprecated [[deprecated("old")]] void f(void);
+noreturn [[noreturn]] void stop(void){for(;;){}}
+variadic int f(...){return 42;}
+unnamed int f(int,int b){return b;}
+constexprptr constexpr int *p=nullptr;
!auto auto a;
!multiple void f(void){auto i=1,j=2;}
!constexpr constexpr int x;
!mutable int x;constexpr int y=x;
!sign signed unsigned int i;
!type long float x;
!bitzero unsigned _BitInt(0) a;
!bitone _BitInt(1) a;
!width struct S{unsigned x:33;};
!field struct S{int x;int x;};
!flex struct S{int x[];};
!recursive struct S{struct S s;};
!enum enum E:unsigned char{A=256};
!qual _Atomic(const int) x;
!atomic _Atomic(int[3]) x;
!restrict restrict int i;
!align alignas(1) int i;
!align3 alignas(3) int i;
!array int a[-1];
!zero int a[0];
!vla int n;int a[n];
!function int f(void)[2];
!initializer int a[2]={1,2,3};
!designate int a[2]={[3]=1};
!storage static extern int x;
!inline inline int x;
!typedef typedef int T;typedef double T;
!void void x;
!params int f(void,int);
""")
section='6.8'
checks("""
label goto a;a:int x=42;@x==42
endlabel {goto a;a:}@1
switch int x=0;switch(2){case 2:int y=42;x=y;break;default:break;}@x==42
fallthrough int x=0;switch(1){case 1:x++;[[fallthrough]];case 2:x++;}@x==2
for int s=0;for(int i=0;i<5;i++){if(i==1)continue;s+=i;}@s==9
do int i=0;do{i++;}while(i<3);@i==3
while int i=0;while(1){if(++i==3)break;}@i==3
!break void f(void){break;}
!continue void f(void){continue;}
!case void f(void){case 1:;}
!duplicate void f(int x){switch(x){case 1:;case 1:;}}
!default void f(int x){switch(x){default:;default:;}}
!float void f(double x){switch(x){}}
!goto void f(void){goto missing;}
!label void f(void){a:;a:;}
!return void f(void){return 1;}
!missing int f(void){return;}
!vla void f(int n){goto l;int a[n];l:;}
""")
section='6.9'
checks("""
tentative int x;int x;|@x==0
recursion int f(int n){return n?n*f(n-1):1;}|@f(5)==120
function int f(int,int x){return x;}|@f(0,42)==42
!definition int f(void){return 1;}int f(void){return 2;}
!init int x=1;int x=2;
!old int f(x) int x; {return x;}
""")
section='6.10'
for name,src in {
'paste':'#define CAT(a,b) a ## b\n#define K42 42\n#define X CAT(K,42)',
'string':'#define S(x) #x\n#define X (sizeof(S(a   b))==4?42:1)',
'vaopt':'#define F(x,...) x __VA_OPT__(+ __VA_ARGS__)\n#define X (F(20)+F(20,2))',
'elifdef':'#define A\n#if 0\n#elifdef A\n#define X 42\n#endif',
'elifndef':'#if 0\n#elifndef B\n#define X 42\n#endif',
'true':'#if true && !false\n#define X 42\n#endif',
'hasinclude':'#if __has_include(<stddef.h>)\n#define X 42\n#endif',
'hasattr':'#if __has_c_attribute(maybe_unused)\n#define X 42\n#endif',
'hasembed':'#if __has_embed("data.bin") == __STDC_EMBED_FOUND__\n#define X 42\n#endif',
'embed':'unsigned char a[]={\n#embed "data.bin" limit(1) prefix(1,) suffix(,1)\n};\n#define X (a[0]+a[1]+a[2])',
'empty':'int a[]={\n#embed "data.bin" limit(0) if_empty(42)\n};\n#define X a[0]',
'line':'#define X __LINE__\n#line 42',
'undef':'#define X 3\n#undef X\n#define X 42',
'pragma':'_Pragma("STDC FP_CONTRACT OFF")\n#define X 42',
}.items():case(name,src+'\nint main(void){return X;}')
Path('cases/data.bin').write_bytes(bytes([40,3]))
for name,src in [('warning','#warning probe'),('error','#error probe'),('endif','#if 1'),('arity','#define F(x) x\nint i=F(1,2);'),('redef','#define X 1\n#define X 2'),('param','#define M(a,a) a'),('paste','#define F(x) ## x'),('defined','#define defined 1')]:
 case(name,src+'\nint end;','diag')
section='6.7'
checks("""
vm int n=3;int (*p)[n]=nullptr;@sizeof *p==3*sizeof(int)
vmparam int f(int n,int a[][n]){return a[1][1];}|int a[2][2]={{0},{0,42}};@f(2,a)==42
""")
for n in [1,2,3,7,8,9,15,16,17,23,31,32,33,47,63,64]:
    mask=(1<<n)-1
    checks(f"""wrap{n} volatile unsigned _BitInt({n}) x={mask}ULL;x++;@x==0
narrow{n} volatile unsigned long long x=0xabcdef9876543210ULL;unsigned _BitInt({n}) y=x;@(unsigned long long)y==(x&{mask}ULL)
shift{n} volatile unsigned _BitInt({n}) x=1;@((x<<{n-1})>>{n-1})==1""")
    if n>1:
        checks(f"""signed{n} volatile _BitInt({n}) x=-1;@(long long)x==-1
promote{n} _Generic((_BitInt({n}))1+(_BitInt({n}))0,_BitInt({n}):1,default:0)""")
section='6.4'
checks("""
brace int a<:2:> = <%1,2%>;@a<:1:> ==2
""")
case('hash','%:define A 42\nint main(void){return A;}')
case('hashhash','#define F(x,y) x %:%: y\nint main(void){return F(4,2);}')
section='6.5'
checks("""
!funcptr int f(void);int x=sizeof(*&f);
!alignfunc typedef int F(void);int x=alignof(F);
!arrayfunc void f(void);int g(void){return sizeof f;}
!expr void f(void){int *p;*p=1.0+nullptr;}
""")
section='6.7'
checks("""
!union union U{union U x;};
!incomplete struct T;struct S{struct T t;};
!notlast struct S{int a[];int i;};
!flexunion union U{int x;int a[];};
!unnamed struct S{int :3;int x[];};
!duplicate enum E{X,X};
!enumtype enum E:float{A};
!arrayqual _Atomic(int(int)) a;
!bitbool struct S{bool b:2;};
!noninteger struct S{double d:3;};
""")
# Regression boundaries.
section='6.7'
checks("""
selfptr struct Node{int n;struct Node *next;};|struct Node x={42,nullptr};@x.n==42&&!x.next
flexptr struct S{int n;char bytes[];};|struct S s={.n=42};@s.n==42
!selfafter struct S{int n;struct S s;};
!tail struct S{int n;int x[];int y;};
!comma struct S{int n,x[],y;};
""")
section='6.5'
checks("""
ptrsize int f(void){return 1;}|int (*p)(void)=&f;@sizeof(&f)==sizeof p&&sizeof(&*p)==sizeof p
!deref void f(int (*p)(void)){(void)sizeof(*p);}
""")
section='6.10'
case('spell','%:define S(x) %: x\nint main(void){return sizeof(S(<:))==3&&S(<:)[0]==\'<\'&&S(<:)[1]==\':\'?42:1;}')
case('mixed','#define F(a,b) a %:%: b\n#define X 4 %:%: 2\nint main(void)<%return X==F(4,2)?42:1;%>')
case('pasted','#define CAT(a,b) a ## b\nint main(void){int x CAT(<,:) 1 :> = {42};return x[0];}')
case('edge','%:define F(x) x %:%:\nint i;','diag')
case('badstr','%:define S(x) %: y\nint i;','diag')
