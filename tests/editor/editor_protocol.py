"""End-to-end JSON-RPC, unsaved diagnostics and CLI formatting."""
import json
import subprocess as sp
import sys
import tempfile
from pathlib import Path

tool=Path(sys.argv[1] if len(sys.argv)>1 else 'tge.exe').resolve()
def run(*args,data='',code=0):
    p=sp.run([tool,*args],cwd=wd,input=data.encode(),capture_output=True,timeout=25)
    assert p.returncode==code,(args,p.returncode,p.stderr,p.stdout)
    return p.stdout.decode()
def send(method,params=None,rid=None):
    j={'jsonrpc':'2.0','method':method,'params':params or {}}
    if rid is not None:j['id']=rid
    b=json.dumps(j).encode()
    parts.append(f'Content-Length: {len(b)}\r\n\r\n'.encode()+b)
def talk():
    proc=sp.run([tool,'clsp','--stdio'],cwd=wd,input=b''.join(parts),capture_output=True,timeout=25)
    assert proc.returncode==0,(proc.returncode,proc.stdout,proc.stderr)
    out=proc.stdout
    replies=[]
    while out:
        hdr,out=out.split(b'\r\n\r\n',1)
        assert hdr.startswith(b'Content-Length: ')
        n=int(hdr.split(b':')[1])
        replies.append(json.loads(out[:n]))
        out=out[n:]
    return replies

with tempfile.TemporaryDirectory() as temp:
    wd=Path(temp)
    code='int main(void){int value=3;return value+2;}'
    expect='int main(void) {\n  int value = 3;\n  return value + 2;\n}\n'
    assert run('cformat',data=code)==expect
    assert run('cformat','--style=LLVM',data=expect)==expect
    assert run('cformat','--style={IndentWidth: 4}',data=code)==expect.replace('  ','    ')
    path=wd/'example test.c'
    path.write_bytes(code.encode())
    run('cformat','--dry-run','--Werror',path,code=1)
    assert path.read_bytes()==code.encode()
    run('cformat','-i',path)
    assert path.read_bytes()==expect.encode()
    run('cformat','--check',path)
    cfg=wd/'.tge-c-format'
    cfg.write_text('BasedOnStyle: LLVM\nIndentWidth: 4\nBreakBeforeBraces: Allman\n')
    formatted=run('cformat',path)
    assert ')\n{\n    int value' in formatted,formatted
    assert run('cformat','--assume-filename='+str(path),data=code)==formatted
    cfg.write_text('BadKey: 1\n')
    run('cformat','-i',path,code=2)
    assert path.read_bytes()==expect.encode()
    cfg.unlink()
    tricky='#define F(a) ((a)+1)\nint f(){char*s="日本語 + ;";/* x */return F(1);}\n'
    x=run('cformat',data=tricky)
    assert '#define F(a) ((a)+1)' in x and '"日本語 + ;"' in x
    assert x==run('cformat',data=x),x
    raw='#define V(x) \\\r\n  (x)\r\nint f(){return V(2);}\r\n'
    out=run('cformat',data=raw)
    assert out.startswith(raw.split('int f')[0]) and out==run('cformat',data=out)
    disabled='// clang-format off\n   int    keep  =3;\n// clang-format on\n'
    assert run('cformat',data=disabled)==disabled
    busy=Path(str(path)+'.tge-format.tmp')
    busy.write_bytes(b'keep')
    path.write_bytes(code.encode())
    run('cformat','-i',path,code=2)
    assert path.read_bytes()==code.encode() and busy.read_bytes()==b'keep'
    busy.unlink()
    path.write_bytes(expect.encode())
    (wd/'compile_flags.txt').write_text('-DPROJECT_ID=7\n-Iinc\n')
    (wd/'inc').mkdir()
    (wd/'inc'/'feature.h').write_text('#define FEATURE 5\n')
    parts=[]
    uri=path.as_uri()
    doc={'uri':uri}
    def opened(s):
        send('textDocument/didOpen',{'textDocument':dict(doc,languageId='c',version=1,text=s)})
    send('initialize',{},0)
    send('initialized')
    opened('int x=;\n')
    send('textDocument/didChange',{'textDocument':dict(doc,version=2),'contentChanges':[{'text':code}]})
    pos={'line':0,'character':code.rindex('value')+2}
    for m in ('completion','hover','definition'):
        send('textDocument/'+m,dict(textDocument=doc,position=pos),m)
    send('textDocument/formatting',dict(textDocument=doc,options=dict(tabSize=2,insertSpaces=True)),4)
    send('textDocument/didChange',{'textDocument':dict(doc,version=3),'contentChanges':[{'text':'/*あ😀*/'+code}]})
    start=code.index('3')+7
    send('textDocument/didChange',{'textDocument':dict(doc,version=4),'contentChanges':[{'range':{'start':{'line':0,'character':start},'end':{'line':0,'character':start+1}},'text':''}]})
    valid='#include <feature.h>\nint main(void){return PROJECT_ID+FEATURE;}\n'
    send('textDocument/didChange',{'textDocument':dict(doc,version=5),'contentChanges':[{'text':valid}]})
    send('textDocument/didChange',{'textDocument':dict(doc,version=6),'contentChanges':[{'text':'int f(void){int unused;return 0;}'}]})
    header='#include <stdio.h>\nint f(void){return pri;}'
    send('textDocument/didChange',{'textDocument':dict(doc,version=7),'contentChanges':[{'text':header}]})
    send('textDocument/completion',dict(textDocument=doc,position={'line':1,'character':len('int f(void){return pri')}),11)
    send('textDocument/didClose',{'textDocument':doc})
    send('unknown',{},8)
    send('shutdown',{},9)
    send('exit')
    replies=talk()
    ans={r['id']:r for r in replies if 'id' in r}
    assert ans[0]['result']['capabilities']['textDocumentSync']['change']==2
    ds=[r['params']['diagnostics'] for r in replies if 'method' in r]
    assert len(ds)==8 and ds[0] and not ds[1] and not ds[2] and ds[3] and not ds[4] and ds[5][0]["severity"]==2 and not ds[7],ds
    assert "printf" in {v["label"] for v in ans[11]["result"]},ans[11]
    assert 'value' in {v['label'] for v in ans['completion']['result']}
    assert 'int value' in ans['hover']['result']['contents']['value']
    assert ans['definition']['result']['range']['start']['character']==code.index('value')
    assert ans[4]['result'][0]['newText']==expect
    assert ans[8]['error']['code']==-32601 and ans[9]['result'] is None
    assert path.read_bytes()==expect.encode()
print('LSP framing, UTF-16 changes, diagnostics, completion, navigation and format OK')
