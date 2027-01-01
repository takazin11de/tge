"""Read PE images without loading them. Build AMD64 short-import archives."""
import argparse
import json
from pathlib import Path
import re
import struct
import sys


def require(condition, message):
    if not condition:
        raise ValueError(message)


class PE:
    def __init__(self, data):
        self.data = data
        require(data[:2] == b'MZ', 'missing DOS header')
        pe = self.unpack('I', 60)[0]
        require(data[pe:pe+4] == b'PE\0\0', 'missing PE signature')
        self.machine, count, length, self.flags = self.unpack('HH12xHH', pe+4)
        opt = pe+24
        magic = self.unpack('H', opt)[0]
        require(magic in (0x10b, 0x20b), 'unknown optional header')
        self.width = 8 if magic == 0x20b else 4
        self.fmt = 'Q' if self.width == 8 else 'I'
        self.base = self.unpack(self.fmt, opt+32-self.width)[0]
        head = 112 if self.width == 8 else 96
        require(length >= head and count <= 96, 'invalid PE header')
        self.headers = self.unpack('I', opt+60)[0]
        n = self.unpack('I', opt+head-4)[0]
        require(head+8*n <= length, 'invalid directory count')
        self.dirs = [self.unpack('II', opt+head+i*8) for i in range(n)]
        self.sections = []
        for i in range(count):
            virtual, va, size, offset, flags = self.unpack('IIII12xI', opt+length+40*i+8)
            require(not size or offset+size <= len(data), 'truncated section')
            self.sections.append((va, offset, size, virtual, flags))

    def unpack(self, fmt, pos):
        return struct.unpack_from('<'+fmt, self.data, pos)

    def directory(self, index):
        return self.dirs[index] if index < len(self.dirs) else (0, 0)

    def span(self, rva):
        if 0 < rva < self.headers:
            return rva, min(self.headers, len(self.data))
        for va, off, size, _, _ in self.sections:
            if va <= rva < va+size:
                return off+rva-va, off+size
        raise ValueError(f'unmapped RVA 0x{rva:x}')

    def read(self, fmt, rva):
        pos, end = self.span(rva)
        require(pos+struct.calcsize('<'+fmt) <= end, 'truncated RVA data')
        return self.unpack(fmt, pos)

    def string(self, rva):
        pos, end = self.span(rva)
        stop = self.data.find(b'\0', pos, min(end, pos+65536))
        require(stop > pos, 'invalid PE string')
        s = self.data[pos:stop].decode('ascii')
        require(s.isprintable(), 'control character in PE name')
        return s

    def imports(self):
        budget = 1000000
        for index, fmt, mode in [(1,'5I','normal'),(13,'8I','delay')]:
            start, size = self.directory(index)
            if not start:
                continue
            step = struct.calcsize('<'+fmt)
            for delta in range(0, size-step+1, step):
                row = self.read(fmt, start+delta)
                if not any(row):
                    break
                bias = 0
                if index == 1:
                    dll, table = row[3], row[0] or row[4]
                else:
                    bias = 0 if row[0] & 1 else self.base
                    dll, table = row[1]-bias, (row[4] or row[3])-bias
                name = self.string(dll)
                while True:
                    budget -= 1
                    require(budget >= 0, 'excessive import table')
                    value = self.read(self.fmt, table)[0]
                    if not value:
                        break
                    ordinal = bool(value >> (self.width*8-1))
                    yield dict(kind=mode, dll=name,
                               name=None if ordinal else self.string(value-bias+2),
                               ordinal=value & 65535 if ordinal else None)
                    table += self.width
            else:
                raise ValueError('unterminated import directory')

    def exports(self):
        start, size = self.directory(0)
        require(start and size >= 40, 'no export directory')
        _, base, count, named, funcs, names, ords = self.read('12x7I', start)
        require(count <= 1000000 and named <= 1000000, 'excessive export table')
        lookup = {}
        for i in range(named):
            slot = self.read('H', ords+2*i)[0]
            require(slot < count, 'invalid export index')
            lookup.setdefault(slot, []).append(self.string(self.read('I', names+4*i)[0]))
        for slot in range(count):
            addr = self.read('I', funcs+4*slot)[0]
            if not addr:
                continue
            ordinal = base+slot
            forward = self.string(addr) if start <= addr < start+size else None
            data = not forward and any(va <= addr < va+max(length,virtual) and
                                      not flags & 0x20000000
                                      for va,_,length,virtual,flags in self.sections)
            for name in lookup.get(slot, [None]):
                yield name, ordinal, data, forward


def token(s):
    require(s and s.isascii() and s.isprintable() and '"' not in s, 'invalid DEF name')
    return '"'+s+'"' if re.search(r'[\s;=]',s) or s.upper() in ('EXPORTS','LIBRARY') else s


def definition(pe, dll):
    lines = ['LIBRARY '+token(dll), 'EXPORTS']
    for name, ordinal, data, forward in pe.exports():
        line = '    '+token(name or f'ordinal_{ordinal}')+f' @{ordinal}'
        if not name:
            line += ' NONAME'
        if data:
            line += ' DATA'
        if forward:
            line += ' ; forwarded to '+forward
        lines.append(line)
    require(len(lines)>2, 'no exports')
    return '\n'.join(lines)+'\n'


def parse_def(source, override=None):
    dll = None
    exports = False
    entries = {}
    for no, line in enumerate(source.splitlines(),1):
        words = re.findall(r'"[^"]*"|;.*|[^\s;"]+|"',line)
        if words and words[-1].startswith(';'):
            words.pop()
        if not words:
            continue
        where = f'DEF line {no}'
        require('"' not in words, where+': unterminated quote')
        if words[0].upper()=='LIBRARY':
            require(len(words)==2 and not exports and not dll, where+': invalid LIBRARY')
            dll=words[1].strip('"')
            continue
        if words[0].upper()=='EXPORTS':
            exports=True
            words.pop(0)
            if not words:
                continue
        require(exports,where+': expected EXPORTS')
        # The client imports the public name, not the DLL internal target.
        if len(words)>1 and words[1]=='=':
            require(len(words)>2, where+': missing internal name')
            del words[1:3]
        name = words.pop(0)
        if not name.startswith('"'):
            name=name.split('=',1)[0]
        name=name.strip('"')
        token(name)
        flags=set()
        ordinal=None
        for opt in words:
            if re.fullmatch(r'@[0-9]+',opt):
                require(ordinal is None,where+': duplicate ordinal')
                ordinal=int(opt[1:])
                require(1<=ordinal<=65535, where+': ordinal out of range')
            else:
                require(opt.upper() in ('DATA','NONAME','PRIVATE'), where+': unsupported '+opt)
                flags.add(opt.upper())
        if 'PRIVATE' in flags:
            continue
        require(name not in entries,where+': duplicate '+name)
        require('NONAME' not in flags or ordinal,where+': NONAME requires ordinal')
        entries[name]=(ordinal if 'NONAME' in flags else 0,'DATA' in flags)
    dll=override or dll
    require(dll and entries,'missing LIBRARY (or --dll) or no public exports')
    token(dll)
    require('/' not in dll and '\\' not in dll, 'DLL must be a file name')
    return (dll if '.' in dll else dll+'.dll'), entries


def archive(dll, entries):
    def member(name,b):
        h=f'{name:<16}{0:<12}{0:<6}{0:<6}{"644":<8}{len(b):<10}`\n'.encode()
        return h+b+b'\n'*(len(b)%2)
    def be(n):
        return struct.pack('>I',n)
    body=bytearray()
    idx={}
    for i,(name,(ordinal,data)) in enumerate(sorted(entries.items())):
        payload=(name+'\0'+dll+'\0').encode('ascii')
        flags=(0 if ordinal else 4) | int(data)
        obj=struct.pack('<HHHHIIHH',0,65535,0,0x8664,0,len(payload),ordinal,flags)+payload
        for symbol in (['__imp_'+name] if data else [name,'__imp_'+name]):
            require(symbol not in idx, 'duplicate archive symbol '+symbol)
            idx[symbol]=len(body)
        body.extend(member(f'i{i}.obj/',obj))
    keys=sorted(idx)
    def index(base):
        return member('/',be(len(idx))+b''.join(be(base+idx[x]) for x in keys)+
                      b''.join(x.encode('ascii')+b'\0' for x in keys))
    return b'!<arch>\n'+index(8+len(index(0)))+body


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    sub=parser.add_subparsers(dest='cmd',required=True)
    for cmd in ('dll2def','def2a','imports'):
        p=sub.add_parser(cmd)
        p.add_argument('input',type=Path)
        p.add_argument('-o','--output',type=Path)
        if cmd=='imports':
            p.add_argument('--json',action='store_true')
        else:
            p.add_argument('--dll',help='override DLL name')
    args=parser.parse_args()
    path=args.input
    out=args.output
    try:
        if args.cmd=='imports':
            rows=list(PE(path.read_bytes()).imports())
            if args.json:
                result=json.dumps(rows,indent=2)+'\n'
            else:
                result=''.join('{}\t{}\t{}\n'.format(r['kind'],r['dll'],r['name'] or '#'+str(r['ordinal'])) for r in rows)
            if not out:
                sys.stdout.write(result)
                return
            payload=result.encode('utf8')
        elif args.cmd=='dll2def':
            pe=PE(path.read_bytes())
            require(pe.flags & 0x2000,'not a DLL')
            payload=definition(pe,args.dll or path.name).encode('ascii')
            out=out or path.with_suffix('.def')
        else:
            payload=archive(*parse_def(path.read_text(encoding='utf-8-sig'),args.dll))
            out=out or path.with_name('lib'+path.stem+'.a')
        require(path.resolve()!=out.resolve() and not (out.exists() and path.samefile(out)), 'refusing to overwrite input')
        out.write_bytes(payload)
    except (OSError,ValueError,struct.error) as error:
        parser.error(str(error))


if __name__=='__main__':
    main()
