"""Use real framed requests and an unsaved header in a separate directory."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile

tool=Path(sys.argv[1] if len(sys.argv)>1 else 'tge.exe').resolve()
with tempfile.TemporaryDirectory() as root:
    wd=Path(root)
    inc=wd/'my includes'
    inc.mkdir()
    src=wd/'demo.c'
    src.write_text('not the open document')
    header=inc/'shape.h'
    (inc/'api.h').write_text('#include "shape.h"\nint blend(int left, int right);\n')
    header.write_text('typedef struct Shape { int obsolete; } Shape;\n')
    doc={'uri':src.as_uri()}
    parts=[]
    def msg(method,params=None,key=None):
        payload=dict(jsonrpc='2.0',method=method,params=params or {})
        if key is not None:payload['id']=key
        data=json.dumps(payload).encode()
        parts.append(f'Content-Length: {len(data)}\r\n\r\n'.encode()+data)
    def open_doc(path,text):
        msg('textDocument/didOpen',dict(textDocument=dict(uri=path.as_uri(),version=1,text=text,languageId='c')))
    def request(method,code,needle,key):
        before=code[:code.rindex(needle)+len(needle)]
        pos={'line':before.count('\n'),'character':len(before.split('\n')[-1].encode('utf-16-le'))//2}
        msg('textDocument/'+method,dict(textDocument=doc,position=pos),key)
    msg('initialize',{},0)
    msg('initialized')
    open_doc(header, 'typedef struct Shape { int width, height; union { int left; int right; }; } Shape;\n')
    code=('#include <api.h>\n#ifndef TEST_PROJECT\n#error no project flags\n#endif\n'
          'int f(Shape *p, Shape item){return blend(blend(1,2), p->width)+item.left;}\n')
    open_doc(src,code)
    request('definition',code,'<api.',8)
    request('completion',code,'p->',1)
    request('completion',code,'item.l',2)
    request('signatureHelp',code,'blend(1,2), ',3)
    request('definition',code,'blend(ble',4)
    request('hover',code,'blend(ble',5)
    msg('textDocument/didChange',dict(textDocument=dict(doc,version=2),contentChanges=[{'text':code.replace('p->width','p->he')}]))
    request('completion',code.replace('p->width','p->he'),'p->he',6)
    msg('textDocument/didChange',dict(textDocument=dict(doc,version=1),contentChanges=[{'text':'int bad;'}]))
    (wd/'local.h').write_text('int local_value;')
    doc={'uri':(wd/'navigation.c').as_uri()}
    nav='#include "local.h"\n#include <stdio.h>\n'
    open_doc(wd/'navigation.c',nav)
    request('definition',nav,'local.',9)
    request('definition',nav,'stdio.',10)
    doc={'uri':src.as_uri()}
    msg('shutdown',{},7)
    msg('exit')
    for options in [dict(arguments=['clang','-I','my includes','-DTEST_PROJECT=1','-c','demo.c']),
                    dict(command='clang -I"my includes" -DTEST_PROJECT=1 -c demo.c')]:
        (wd/'compile_commands.json').write_text(json.dumps([dict(file='demo.c',directory=str(wd),**options)]))
        p=subprocess.run([tool,'clsp'],cwd=wd,input=b''.join(parts),capture_output=True,timeout=30)
        assert p.returncode==0,(p.returncode,p.stderr,p.stdout)
        buf=p.stdout
        replies={}
        diag=[]
        while buf:
            h,buf=buf.split(b'\r\n\r\n',1)
            size=int(h.split(b':')[1])
            r=json.loads(buf[:size]);buf=buf[size:]
            if 'id' in r:replies[r['id']]=r['result']
            elif r['params']['uri']==doc['uri']:diag.append(r['params'])
        assert replies[9]['uri']==(wd/'local.h').as_uri(),replies[9]
        assert replies[10]['uri']==(tool.parent/'include'/'stdio.h').as_uri(),replies[10]
        assert replies[8]['uri']==(inc/'api.h').as_uri(),replies[8]
        assert len(diag)==2 and not diag[0]['diagnostics'] and diag[1]['version']==2 and diag[1]['diagnostics'],diag
        assert {x['label'] for x in replies[1]}=={'width','height','left','right'},replies
        assert [x['label'] for x in replies[2]]==['left'],replies
        assert replies[3]['activeParameter']==1 and len(replies[3]['signatures'][0]['parameters'])==2,replies
        assert replies[4]['uri']==(inc/'api.h').as_uri(),replies[4]
        assert 'int blend(' in replies[5]['contents']['value']
        assert [x['label'] for x in replies[6]]==['height']
    assert 'obsolete' in header.read_text()
print('Semantic member completion, unsaved includes, project flags and call signatures OK')
with tempfile.TemporaryDirectory() as temp:
    cfg=Path(temp)/'.tge-c-format'
    cfg.write_text('BasedOnStyle: LLVM\nPointerAlignment: Left\nColumnLimit: 22\nContinuationIndentWidth: 3\nSortIncludes: Never\n')
    def fmt(data):
        return subprocess.check_output([tool,'cformat'],input=data,cwd=temp,timeout=10)
    raw=b'// clang-format off\r\n   int    keep;  \r\n\r\n\r\n\r\n// clang-format on\r\n'
    result=fmt(raw+b'int func(int *p,int second,int last){return *p;}\r\n')
    assert result.startswith(raw) and b'int* p,\r\n   int second' in result,result
    assert fmt(result)==result
    assert fmt(b'int *foo;')==b'int* foo;\n'
print('Continuation indentation, pointer alignment and disabled regions OK')

with tempfile.TemporaryDirectory() as temp:
    def formatted(text):
        return subprocess.check_output([tool,'cformat'],input=text,cwd=temp,timeout=10)
    original=b'int f(int x)\r\n{\r\n\tif(x)\r\n\t{\r\n\t\treturn x;\r\n\t}\r\n\treturn 0;\r\n}\r\n'
    expected=b'int f(int x) {\r\n  if (x) {\r\n    return x;\r\n  }\r\n  return 0;\r\n}\r\n'
    (Path(temp)/'.tge-c-format').write_text('BasedOnStyle: LLVM\nIndentWidth: 2\nTabWidth: 2\nUseTab: Never\nBreakBeforeBraces: Attach\n')
    assert formatted(original)==expected and formatted(expected)==expected
    assert b'// keep\n{' in formatted(b'int f(void) // keep\n{ return 1; }')
    assert b'#endif\n{' in formatted(b'int f(void)\n#if X\n#endif\n{ return 0; }')
    (Path(temp)/'.tge-c-format').write_text('BreakBeforeBraces: Allman\nIndentWidth: 4\n')
    assert b'int f(int x)\r\n{\r\n    if (x)' in formatted(expected)
print('Attach, CRLF, comments, directives and explicit Allman override OK')
