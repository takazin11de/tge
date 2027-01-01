"""Optional Windows verification using Python 3.12. No external packages."""
import operator, os, pathlib, random, struct, subprocess, tempfile
root=pathlib.Path(__file__).resolve().parents[1]
compiler=root/'tge.exe'
def run():
    rng=random.Random(23)
    decls=[]
    cases=[]
    for i in range(1000):
        union=rng.random()<.2
        head=('union' if union else 'struct')+' T'+str(i)
        fields=[]
        for j in range(rng.randint(3,12)):
            typ,bits=rng.choice([('unsigned char',8),('unsigned short',16),('unsigned int',32),('unsigned long long',64),('signed int',32),('bool',1),('unsigned _BitInt(11)',11)])
            width=rng.randint(1,bits)
            if rng.random()<.2: width=None
            elif j and rng.random()<.15:width=0
            name='' if width==0 or (j and width and rng.random()<.12) else 'v'+str(j)
            fields.append((typ,name,width,bits))
        decls.append(head+' { '+' '.join(typ+' '+name+(':'+str(w) if w!=None else '')+';' for typ,name,w,b in fields)+' };')
        cases.append((head,fields,union))
    layouts=(root/'tests'/'layouts.txt').read_text().splitlines()
    assert len(layouts)==len(cases)
    expected=bytearray()
    spans=[]
    src=[]
    for i,(head,fields,union) in enumerate(cases):
        a,b=layouts[i].split(':')
        size,al=map(int,a.split())
        offsets=list(map(int,b.split()))
        assert len(offsets)==len(fields)
        src.append(decls[i])
        src.append(f'static_assert(sizeof({head})=={size});static_assert(alignof({head})=={al});')
        packed=0
        values=[]
        named=[j for j,x in enumerate(fields) if x[1]]
        if union:named=[rng.choice(named)]
        for j in named:
            typ,name,w,bits=fields[j]
            n=w or bits
            v=rng.getrandbits(n)
            values.append(f'.{name}={v}ULL')
            packed|=v<<offsets[j]
        src.append(head+' g'+str(i)+'={'+','.join(values)+'};')
        expected.extend(bytes(-len(expected)%8))
        spans.append((len(expected),size))
        expected.extend(packed.to_bytes(size,'little'))
    src.append('int main(void){return 0;}')
    pathlib.Path('oracle.c').write_text('\n'.join(src))
    subprocess.run([compiler,'cc','oracle.c','-o','oracle.exe'],check=True)
    pe=pathlib.Path('oracle.exe').read_bytes()
    pos=struct.unpack_from('<I',pe,452)[0]
    got=pe[pos:pos+len(expected)]
    for i,(off,n) in enumerate(spans):
        assert got[off:off+n]==expected[off:off+n],(i,src[3*i:3*i+3],layouts[i],got[off:off+n].hex(),expected[off:off+n].hex())
    print('matched:',len(cases),sum(len(c[1]) for c in cases),sum(c[2] for c in cases))
    
    r=random.Random(392)
    opfn={'+=':operator.add,'-=':operator.sub,'^=':operator.xor,'|=':operator.or_,'&=':operator.and_}
    ops=['=','+=','-=','^=','|=','&=']
    for batch in range(10):
        lines=['int main(void){']
        for i in range(100):
            n=r.choice([8,16,32,64])
            typ={8:'char',16:'short',32:'int',64:'long long'}[n]
            signed=r.randrange(2)
            shift=r.randrange(n)
            w=r.randint(1,n-shift)
            pad=f'unsigned {typ} :{shift};' if shift else ''
            field=f'{"signed" if signed else "unsigned"} {typ} a:{w};'
            raw=r.getrandbits(n)
            mask=(1<<w)-1
            op=r.choice(ops)
            rhs=r.getrandbits(28)
            v=(raw>>shift)&mask
            ans=(rhs if op=='=' else opfn[op](v,rhs))&mask
            updated=(raw&~(mask<<shift))|(ans<<shift)
            if signed and ans>>(w-1):ans-=1<<w
            lines.append(f'{{union {{unsigned {typ} u;struct {{{pad}{field}}} s;}} x={{.u={raw}ULL}};')
            lines.append(f'x.s.a{op}{rhs};if(x.u!={updated}ULL || x.s.a!={ans & ((1<<64)-1)}ULL)return {i+1};}}')
        lines.append('return 0;}')
        pathlib.Path('rand.c').write_text('\n'.join(lines))
        subprocess.run([compiler,'cc','-o','rand.exe','rand.c'],check=True)
        t=subprocess.run([pathlib.Path('rand.exe').resolve()])
        if t.returncode!=0:raise Exception((batch,t.returncode,lines[2*t.returncode-1:2*t.returncode+1]))
    print("1000 updates passed")

if __name__=='__main__':
    cwd=os.getcwd()
    with tempfile.TemporaryDirectory() as directory:
        try:
            os.chdir(directory)
            run()
        finally:
            os.chdir(cwd)
