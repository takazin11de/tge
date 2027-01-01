"""C17 common subset. No dependence on the size of long or plain char signedness."""
from random import Random
PRE = '''typedef unsigned int U;
typedef unsigned long long W;
typedef long long I;
_Static_assert(sizeof(U)==4 && sizeof(W)==8 && sizeof(int)==4, "data model");
struct Pair{W x,y;};
struct Large{W a,b,c;};
struct Bits{unsigned a:5,b:11,c:16;};
static struct Pair swap(struct Pair p){struct Pair q={p.y,p.x};return q;}
static struct Large move3(struct Large p){struct Large q={p.b,p.c,p.a};return q;}
static W args(U a,W b,int c,U d,W e,int f,W g,U h){return a+3*b+5*(W)c+7*d+11*e+13*(W)f+17*g+19*h;}
static double mix(double a,int b,double c,int d,double e,int f){return a+b*2+c*4+d*8+e*16+f*32;}
static U add(U a,U b){return a+b;}
static U sub(U a,U b){return a-b;}
'''
def cases(seed):
    rng=Random(seed)
    for n in (32,64):
        mask=(1<<n)-1
        typ,suf=('U','U') if n==32 else ('W','ULL')
        edge=[0,1,2,3,7,15,31,63,127,255,65535,65536,2**(n-1)-1,2**(n-1),mask-1,mask]
        for i in range(128):
            a=edge[i] if i<len(edge) else rng.getrandbits(n)
            b=rng.getrandbits(n)
            d=[1,2,3,5,7,9,10,31,37,63,127,255,65537,2**(n-1),mask-1,mask][i%16]
            k=i%n
            v=(a*b+((a<<k)^(b>>(n-1-k))))&mask
            head=f'volatile {typ} a={a}{suf},b={b}{suf};'
            yield f'u{n}-div',head+f'return a/{d}{suf}=={a//d}{suf} && a%{d}{suf}=={a%d}{suf};'
            yield f'u{n}-mix',head+f'return a*b+((a<<{k})^(b>>{n-1-k}))=={v}{suf};'
            yield f'u{n}-mul',head+f'return a*{d}{suf}=={a*d&mask}{suf} && (a<b)=={int(a<b)};'
            s=a-(1<<n) if a>>(n-1) else a
            div=[2,3,5,7,8,10,31,127,256,65535,-2,-3,-5,-7,-16,-127][i%16]
            q=abs(s)//abs(div)*(-1 if (s<0)!=(div<0) else 1)
            st,ss=('int','') if n==32 else ('I','LL')
            lit=f'(-{abs(s)-1}{ss}-1)' if s<0 else f'{s}{ss}'
            yield f'i{n}-div',f'volatile {st} a={lit};return a/({div}{ss})=={q}LL && a%({div}{ss})=={s-q*div}LL;'
    for i in range(32):
        x,y,z=[rng.getrandbits(32) for _ in range(3)]
        a,b,c=[rng.randrange(1,1000) for _ in range(3)]
        h=f'volatile U x={x}U,y={y}U,z={z}U;'
        yield 'convert',h+f'return (unsigned char)x=={x%256} && (unsigned short)y=={y%65536} && (W)(double)z=={z}ULL;'
        yield 'bits',h+f'struct Bits t={{x,y,z}};t.b+=3;return t.a=={x%32} && t.b=={(y+3)%2048} && t.c=={z%65536};'
        yield 'abi-record',h+'struct Pair p={x,y};struct Pair q=swap(p);struct Large s={x,y,z};struct Large t=move3(s);return q.x==y&&q.y==x&&p.x==x&&t.a==y&&t.b==z&&t.c==x&&s.a==x;'
        yield 'abi-stack',h+f'return args(x,y,-3,2,z,-4,y,7)=={(x+20*y+11*z+80)%2**64}ULL;'
        yield 'abi-float',f'volatile double a={a}.25,c={c}.5;return mix(a,{b},c,-1,0.125,3)=={a+0.25+2*b+4*(c+.5)-8+2+96};'
        yield 'fp',f'volatile double x=-{a}.75,y={b}.5;return (int)x=={-a} && (x+y)*0.5=={(-a-.75+b+.5)/2} && (float)y==y;'
        yield 'indirect',h+f'U (*p)(U,U)=x&1?add:sub;return p(y,z)=={(y+z if x&1 else y-z)%2**32}U;'
        yield 'ptr',f'int v[5]={{0,{a},{b},{c},0}};int *p=v+1,*q=v+4;int s=0;while(p<q)s+=*p++;return s=={a+b+c} && p-v==4;'
        yield 'flow',f'volatile int x={a};int s=0;for(int j=0;j<12;j++){{if((x+j)%3==0)continue;s+=(x+j)%7;}}return s=={sum((a+j)%7 for j in range(12) if (a+j)%3)};'
        yield 'short',h+f'int t=0;if((x&1)&&++t)y++;if((x&1)||++t)z++;return t==1&&y=={(y+(x&1))%2**32}U&&z=={(z+1)%2**32}U;'

def source(batch):
    out=[PRE]
    for j,(name,body) in enumerate(batch,1):
        out.append(f'/* {j}: {name} */ static int test{j}(void){{{body}}}')
    out.append('int main(void){int first=0;')
    for j in range(1,len(batch)+1):
        out.append(f'if(!test{j}() && !first)first={j};')
    return '\n'.join(out+['return first;}',''])
