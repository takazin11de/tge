"""Cross-build tge.exe using Linux x86-64 GCC, binutils and Python 3."""
import subprocess as sp, struct, pathlib, tempfile, os
P=pathlib.Path
source=P('src/driver/tge.c').resolve()
out=P('tge.exe').resolve()
tmp=tempfile.TemporaryDirectory()
os.chdir(tmp.name)
def run(*args):
    return sp.check_output(args,text=True)
run('gcc','-Os','-DBOOT','-mabi=ms','-mno-red-zone','-fpie','-ffreestanding',
    '-fno-stack-protector','-fno-asynchronous-unwind-tables','-c',source,'-o','win.o')
names=run('nm','-u','win.o').split()[1::2]
asm='.text\n'
for name in names:
    asm+=f'.global {name}\n{name}: jmp *slot{name}(%rip)\n'
asm+='.data\n.balign 8\nimports: .long lookup-0x400000,0,0,dll-0x400000,iat-0x400000\n.zero 20\nlookup:\n'
for label in ['', 'slot']:
    if label: asm+='iat:\n'
    for name in names:
        asm+=f'{label}{name if label else "ref"+name}: .quad hint{name}-0x400000\n'
    asm+='.quad 0\n'
asm+='dll: .asciz "ucrtbase.dll"\n'
for name in names:
    asm+=f'.balign 2\nhint{name}: .short 0\n.asciz "{name}"\n'
P('stub.s').write_text(asm)
run('as','stub.s','-o','stub.o')
P('map.ld').write_text('''SECTIONS {
 . = 0x401000;
 .text : { *(.text*) *(.rodata*) }
 . = ALIGN(4096);
 .data : { data_start = .; *(.data*) }
 .bss : { *(.bss*) }
 end_image = .;
}''')
run('ld','-T','map.ld','win.o','stub.o','-o','win')
symbols={s:int(a,16)-0x400000 for a,t,s in (l.split() for l in run('nm','win').splitlines())}
buf=bytearray(512)
def put(at,fmt,*args):struct.pack_into('<'+fmt,buf,at,*args)
def align(x,a):return (x+a-1)&-a
put(0,'2s',b'MZ')
put(60,'I',128)
put(128,'4sHHIIIHH',b'PE',0x8664,2,0,0,0,240,0x23)
put(152,'H',523)
put(168,'6I',symbols['entry'],4096,0x400000,0,4096,512)
put(192,'3I',10,0,6)
put(208,'II',align(symbols['end_image'],4096),512)
put(220,'HH4QII',3,256,1<<20,4096,1<<20,4096,0,16)
put(272,'II',symbols['imports'],40)
put(360,'II',symbols['iat'],8*(len(names)+1))
for i,name in enumerate(['.text','.data']):
    run('objcopy','-O','binary','-j',name,'win','raw')
    data=P('raw').read_bytes()
    rva=symbols['data_start'] if i else 4096
    length=symbols['end_image']-rva if i else len(data)
    raw=align(len(data),512)
    put(156+4*i,'I',raw)
    put(392+40*i,'8s4I12xI',name.encode(),length,rva,raw,len(buf),0xc0000040 if i else 0x60000020)
    buf+=data.ljust(raw,b'\0')
out.write_bytes(buf)
