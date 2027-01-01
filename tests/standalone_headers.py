"""C23 header contract checks for TGE x64. Run from the source root."""
from pathlib import Path
import os, subprocess, sys, tempfile

cc = sys.argv[1:] or [str(Path('tge.exe').resolve())]
runner = [os.environ['TGE_RUNNER']] if os.environ.get('TGE_RUNNER') else []
root = Path(__file__).resolve().parents[1]
checks = 0

def test(name, code, expect=42, extra=None):
    global checks
    src, exe = tmp/(name+'.c'),tmp/(name+'.exe')
    src.write_text(code, encoding='ascii')
    sources=[str(src)]
    if extra is not None:
        other=tmp/(name+'_extra.c')
        other.write_text(extra,encoding='ascii')
        sources.append(str(other))
    p = subprocess.run(cc+['cc']+sources+['-o',str(exe)],capture_output=True,timeout=60)
    if p.returncode:
        print(p.stdout.decode(errors='replace'),p.stderr.decode(errors='replace'))
        raise RuntimeError(name+' failed to compile')
    r = subprocess.run(runner+[str(exe)],timeout=30)
    if r.returncode!=expect: raise RuntimeError((name,r.returncode))
    checks+=1

def header(name):
    return ('#include <'+name+'.h>\n')*2

def require(names):
    return ''.join(f'#ifndef {key}\n#error missing {key}\n#endif\n' for key in names.split())

def check(expr):
    return 'static_assert('+expr+');\n'

def typeof(expr,t):
    return check(f'_Generic(({expr}),{t}:1,default:0)')

main='int main(void){return 42;}\n'
with tempfile.TemporaryDirectory() as d:
    tmp=Path(d)
    headers='float iso646 limits stdalign stdarg stdbit stdbool stddef stdint stdnoreturn string stdlib stdckdint'.split()
    for name in headers:
        code=header(name)
        if name not in ('iso646','stdalign','stdbool','stdnoreturn'):
            code+=check('__STDC_VERSION_'+name.upper()+'_H__==202311L')
        test(name,code+main)
    test('reverse',''.join(header(h) for h in reversed(headers))+main)
    code=header('limits')+check('BOOL_MAX==1 && BOOL_WIDTH==1 && CHAR_BIT==8 && BITINT_MAXWIDTH>=ULLONG_WIDTH && MB_LEN_MAX>=1')
    for k,w in [('CHAR',8),('SCHAR',8),('SHRT',16),('INT',32),('LONG',32),('LLONG',64)]:
        code+=check(f'{k}_WIDTH=={w} && {k}_MAX=={2**(w-1)-1}LL && {k}_MIN==(-{2**(w-1)-1}LL-1)')
        if k!='SCHAR':code+=check(f'U{k}_WIDTH=={w} && U{k}_MAX=={2**w-1}ULL')
    test('bounds',code+main)
    code=header('stdint')
    for w in (8,16,32,64):
        for middle in ('','_LEAST','_FAST'):
            k=f'INT{middle}{w}'
            code+=check(f'{k}_WIDTH=={w} && U{k}_WIDTH=={w} && sizeof({k.lower()}_t)*8=={w} && sizeof(u{k.lower()}_t)*8=={w}')
            code+=check(f'{k}_MAX=={2**(w-1)-1}LL && {k}_MIN==(-{2**(w-1)-1}LL-1) && U{k}_MAX=={2**w-1}ULL')
        for prefix in ('','U'):
            code+=typeof(f'{prefix}INT{w}_C(1)', 'int' if w<32 else ('unsigned ' if prefix else '')+('int' if w==32 else 'long long'))
    for k in ['INTPTR','INTMAX','PTRDIFF']:
        code+=check(f'{k}_WIDTH==64 && {k}_MAX==INT64_MAX && {k}_MIN==INT64_MIN')
    for k in ['UINTPTR','UINTMAX','SIZE']:
        code+=check(f'{k}_WIDTH==64 && {k}_MAX==UINT64_MAX')
    for k in ['WCHAR','WINT']:
        code+=check(f'{k}_WIDTH==16 && {k}_MIN==0 && {k}_MAX==65535')
    code+=check('SIG_ATOMIC_WIDTH==32 && SIG_ATOMIC_MIN==INT32_MIN && SIG_ATOMIC_MAX==INT32_MAX')
    code+=check('sizeof(intptr_t)==8 && sizeof(uintptr_t)==8 && sizeof(intmax_t)==8 && sizeof(uintmax_t)==8')
    code+=typeof('INTMAX_C(1)','long long')+typeof('UINTMAX_C(1)','unsigned long long')
    test('integers',code+main)
    code=header('float')+check('FLT_RADIX==2 && FLT_EVAL_METHOD==0 && DECIMAL_DIG==17')
    body=''
    for k,t,w in [('FLT','float',32),('DBL','double',64),('LDBL','long double',64)]:
        values=(24,6,9,-125,-37,128,38) if w==32 else (53,15,17,-1021,-307,1024,308)
        for key,val in zip('MANT_DIG DIG DECIMAL_DIG MIN_EXP MIN_10_EXP MAX_EXP MAX_10_EXP'.split(),values):
            code+=check(f'{k}_{key}=={val}')
        for key in 'MAX NORM_MAX MIN TRUE_MIN EPSILON SNAN'.split():
            code+=typeof(k+'_'+key,t)
        code+=check(f'{k}_HAS_SUBNORM==1 && {k}_IS_IEC_60559==1')
        code+=f'static {t} sn{k}={k}_SNAN;\n'
        body+=f'if({k}_NORM_MAX!={k}_MAX || {k}_TRUE_MIN<=0 || {k}_TRUE_MIN>={k}_MIN || {k}_EPSILON<=0 || sn{k}==sn{k})return 1;\n'
    code+=typeof('NAN','float')+typeof('INFINITY','float')
    test('fp',code+'int main(void){\n'+body+'return FLT_ROUNDS==1 && NAN!=NAN && INFINITY>FLT_MAX ? 42:2;}')
    code=header('iso646')+require('and and_eq bitand bitor compl not not_eq or or_eq xor xor_eq')
    test('alt',code+'int main(void){int i=3;i and_eq 1;i or_eq 4;i xor_eq 1;return (not 0 and (i bitand 4) and ((i bitor 1) not_eq 4) and ((i xor 4)==0) and (compl 0)==-1) or 0 ? 42:0;}')
    code=header('stddef')+header('stdbool')+header('stdnoreturn')+header('stdalign')
    code+=require('NULL offsetof unreachable noreturn __bool_true_false_are_defined')
    code+=check('__bool_true_false_are_defined==1 && sizeof(size_t)==8 && sizeof(ptrdiff_t)==8 && sizeof(wchar_t)==2 && alignof(max_align_t)==16')
    code+='struct S{char c; int a[2];};\nnoreturn void stop(void);\n'
    code+=check('offsetof(struct S,a[1])==8')+typeof('nullptr','nullptr_t')
    test('common',code+'int main(void){bool b=true; if(!b)unreachable();return NULL==nullptr?42:1;}')
    code=header('stdarg')+require('va_start va_arg va_copy va_end')
    test('args',code+'''int sum(int x,...){va_list a,b;va_start(a);va_copy(b,a);
int v=va_arg(a,int);int w=va_arg(b,int);va_end(a);va_end(b);return x+v+w;}
int main(void){return sum(2,20);}''')
    test('checked',header('stdckdint')+'''int main(void){unsigned char n;
if(!ckd_add(&n,255,1)||n!=0)return 1;
if(!ckd_sub(&n,0,1)||n!=255)return 2;
return ckd_mul(&n,6,7)?3:n;}''')
    code=header('stdbit')+check('__STDC_ENDIAN_NATIVE__==__STDC_ENDIAN_LITTLE__ && __STDC_ENDIAN_LITTLE__!=__STDC_ENDIAN_BIG__')
    ops='leading_zeros leading_ones trailing_zeros trailing_ones first_leading_zero first_leading_one first_trailing_zero first_trailing_one count_zeros count_ones has_single_bit bit_width bit_floor bit_ceil'.split()
    for suffix,t,w in [('uc','unsigned char',8),('us','unsigned short',16),('ui','unsigned int',32),('ul','unsigned long',32),('ull','unsigned long long',64)]:
        body=''
        for j,(op,val) in enumerate(zip(ops,[w-4,0,2,0,1,w-3,1,3,w-2,2,0,4,8,16])):
            rt=t if op in ('bit_floor','bit_ceil') else 'bool' if op=='has_single_bit' else 'unsigned int'
            fn='stdc_'+op
            body+=f'{rt} (*ptr{j})({t})=&{fn}_{suffix};\n'
            body+=f'if(ptr{j}(12)!={val} || {fn}_{suffix}(12)!={val} || {fn}(({t})12)!={val})return {j+1};\n'
        test('bits_'+suffix,code+'int main(void){\n'+body+'return 42;}')
    test('strings',(root/'tests/strings.c').read_text())
    shared=header('stdbit')+header('string')+header('stdlib')
    test('linkage',shared+"""
typedef unsigned int (*Count)(unsigned int);
typedef size_t (*Length)(const char *);
typedef size_t (*Alignment)(const void *);
Count getcount(void); Length getlength(void); Alignment getalignment(void);
int main(void){return getcount()==&stdc_count_ones_ui && getlength()==&strlen &&
getalignment()==&memalignment ? 42 : 1;}
""",extra=shared+"""
typedef unsigned int (*Count)(unsigned int);
typedef size_t (*Length)(const char *);
typedef size_t (*Alignment)(const void *);
Count getcount(void){return &stdc_count_ones_ui;}
Length getlength(void){return &strlen;}
Alignment getalignment(void){return &memalignment;}
""")
    test('namespace',header('stdint')+'int size_t, ptrdiff_t;\n#ifdef NULL\n#error unexpected NULL\n#endif\n'+main)
    test('bit_edges',header('stdbit')+"""
int main(void){
 unsigned int n=0;
 if(stdc_bit_ceil(n++)!=1 || n!=1)return 1;
 if(stdc_leading_zeros(0ULL)!=64||stdc_trailing_ones(~0ULL)!=64)return 2;
 if(stdc_first_leading_zero(~0U)||stdc_first_trailing_one(0U))return 3;
 if(stdc_bit_width(0U)||stdc_bit_floor(0U)||!stdc_has_single_bit(1ULL<<63))return 4;
 return 42;
}""")
    print('C23 header checks:',checks,'programs OK')
