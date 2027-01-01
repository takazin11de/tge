'use strict';
const vscode = require('vscode');
const {spawn} = require('node:child_process');
const path = require('node:path');
const os = require('node:os');
const {workspace, languages, window, commands} = vscode;
const selector = [{language:'c',scheme:'file'},{language:'c',scheme:'untitled'}];
const matches = doc => languages.match(selector, doc) > 0;
const identity = doc => ({uri:doc.uri.toString()});
const position = p => ({line:p.line, character:p.character});
const range = r => new vscode.Range(r.start.line,r.start.character,r.end.line,r.end.character);
let session, diagnostics, log;

async function formatWithClang(doc, executable, token) {
  const fs=require('node:fs/promises');
  const version=doc.version, input=doc.getText();
  const filename=doc.isUntitled ? path.join(workspace.workspaceFolders?.[0]?.uri.fsPath || os.homedir(),'stdin.c') : doc.uri.fsPath;
  let dir=path.dirname(filename), style='LLVM';
  for (;;) {
    const file=path.join(dir,'.tge-c-format');
    try {
      if ((await fs.stat(file)).isFile()) {style='file:'+file;break;}
    } catch(e) {if(e.code!=='ENOENT')throw e;}
    const parent=path.dirname(dir);
    if(parent===dir)break;
    dir=parent;
  }
  if(!path.isAbsolute(executable))throw Error('Set tge.clangFormatPath to an absolute path');
  const output=await new Promise((resolve,reject)=>{
    const child=require('node:child_process').execFile(executable,
      ['--style='+style,'--assume-filename='+filename],
      {windowsHide:true,cwd:os.homedir(),timeout:15000,maxBuffer:16000000,encoding:'utf8'},
      (err,out,stderr)=>err?reject(Error(stderr||err.message)):resolve(out));
    child.stdin.on('error',reject);
    child.stdin.end(input);
  });
  if(token.isCancellationRequested||version!==doc.version)return;
  if(!output&&input.trim())throw Error('Empty clang-format output');
  return input===output?[]:[vscode.TextEdit.replace(new vscode.Range(doc.positionAt(0),doc.positionAt(input.length)),output)];
}

class Session {
  constructor(executable) {
    if (!path.isAbsolute(executable) && /[\\/]/.test(executable))
      throw new Error('Use an absolute path for tge.executable');
    if (!path.isAbsolute(executable)) {
      const fs=require('node:fs');
      const names=process.platform==='win32'&&!/\.exe$/i.test(executable)?[executable+'.exe']:[executable];
      const dirs=(process.env.PATH||'').split(path.delimiter).map(x=>x.replace(/^"|"$/g,'')).filter(x=>path.isAbsolute(x));
      const candidates=dirs.flatMap(dir=>names.map(n=>path.join(dir,n))).filter(f=>{
        try {fs.accessSync(f,fs.constants.X_OK);return fs.statSync(f).isFile();} catch {return false;}
      });
      if(!candidates.length)throw Error(executable+' が PATH にありません。ユーザー設定 tge.executable に絶対パスを指定してください。');
      executable=candidates[0];
      for(const f of candidates.slice(1))log.appendLine('Other PATH candidate: '+f);
    }
    log.appendLine('TGE C '+require('./package.json').version+': '+executable+' clsp --stdio');
    this.pending = new Map();
    this.sent = new Map();
    this.timers = new Map();
    this.serial = 0;
    this.input = Buffer.alloc(0);
    this.proc = spawn(executable,['clsp','--stdio'],{cwd:os.homedir(),windowsHide:true,shell:false});
    this.proc.stdout.on('data',data => {
      try { this.receive(data); } catch (e) { this.fail(e); }
    });
    let stderr='';
    this.proc.stderr.on('data',data => {stderr=(stderr+data.toString()).slice(-2048);log.append(data.toString());});
    this.proc.once('error',e => this.fail(e));
    this.proc.stdin.on('error',e => {if(e.code==='EPIPE'||e.code==='ECONNRESET')setTimeout(()=>this.fail(e),750);else this.fail(e);});
    this.proc.once('close',code => {
      if(this.closed)return;
      const phase=this.ready?'running':'initialize';
      const reason=stderr.includes('unknown command')?'clsp 未対応です。対応する tge.exe を指定してください。':stderr.trim().slice(0,200);
      this.fail(new Error(executable+' '+phase+' exit='+code+' '+reason));
      require('node:child_process').execFile(executable,['--version'],{cwd:os.homedir(),windowsHide:true,timeout:3000},
        (err,out,diag)=>log.appendLine('Version: '+(out||diag||err?.message||'unknown').trim()));
    });
  }
  async init() {
    const root=workspace.workspaceFolders?.[0]?.uri.toString() || null;
    const r=await this.request('initialize',{processId:process.pid,rootUri:root,capabilities:{}});
    if (!r || this.closed) return;
    this.send('initialized',{});
    this.ready=true;
    for (const doc of workspace.textDocuments) this.sync(doc);
    log.appendLine('Started TGE '+(r.serverInfo?.version || ''));
  }
  send(method,params,id) {
    if (this.closed) return;
    const body=Buffer.from(JSON.stringify({jsonrpc:'2.0',id,method,params}));
    if (body.length>8000000) throw new Error('TGE request exceeds 8 MB');
    this.proc.stdin.write(Buffer.concat([Buffer.from('Content-Length: '+body.length+'\r\n\r\n'),body]));
  }
  request(method,params) {
    if (this.closed) return Promise.resolve(null);
    const id=++this.serial;
    return new Promise(resolve=>{
      const timer=setTimeout(()=>{this.pending.delete(id);resolve(null);log.appendLine('Timeout: '+method);},15000);
      this.pending.set(id,value=>{clearTimeout(timer);resolve(value);});
      this.send(method,params,id);
    });
  }
  receive(chunk) {
    this.input=Buffer.concat([this.input,chunk]);
    for (;;) {
      const split=this.input.indexOf('\r\n\r\n');
      if (split<0) return;
      const header=this.input.subarray(0,split).toString();
      const n=Number(/Content-Length:\s*(\d+)/i.exec(header)?.[1]);
      if (!Number.isSafeInteger(n)||n>64000000) throw new Error('Invalid LSP header');
      const end=split+4+n;
      if (this.input.length<end) return;
      const r=JSON.parse(this.input.subarray(split+4,end).toString());
      this.input=this.input.subarray(end);
      if ('id' in r) {
        if (r.error) log.appendLine(r.error.message);
        this.pending.get(r.id)?.(r.result ?? null);
        this.pending.delete(r.id);
      } else if (r.method==='textDocument/publishDiagnostics' && this===session) {
        const p=r.params, doc=workspace.textDocuments.find(d=>d.uri.toString()===p.uri);
        if (!doc || (p.version!=null && doc.version!==p.version)) continue;
        diagnostics.set(doc.uri,p.diagnostics.map(x=>{
          const d=new vscode.Diagnostic(range(x.range),x.message,x.severity-1);
          d.source='TGE';return d;
        }));
      }
    }
  }
  sync(doc) {
    if (!this.ready || this.closed || !matches(doc)) return false;
    const uri=doc.uri.toString(), version=doc.version;
    clearTimeout(this.timers.get(uri));this.timers.delete(uri);
    if (this.sent.get(uri)===version) return true;
    const text=doc.getText();
    if (Buffer.byteLength(text)>4000000 || Buffer.byteLength(JSON.stringify(text))>7900000 || uri.length>16000) {
      this.closeDoc(doc);log.appendLine('Skipped oversized document: '+uri);return false;
    }
    if (this.sent.has(uri)) this.send('textDocument/didChange',{textDocument:{uri,version},contentChanges:[{text}]});
    else this.send('textDocument/didOpen',{textDocument:{uri,version,text,languageId:'c'}});
    this.sent.set(uri,version);
    return true;
  }
  changed(doc) {
    if (!matches(doc)||this.closed) return;
    const uri=doc.uri.toString();
    clearTimeout(this.timers.get(uri));
    this.timers.set(uri,setTimeout(()=>this.sync(doc),workspace.getConfiguration('tge').get('diagnosticDelay',250)));
  }
  closeDoc(doc) {
    const uri=doc.uri.toString();
    clearTimeout(this.timers.get(uri));this.timers.delete(uri);
    if(this.sent.delete(uri)) this.send('textDocument/didClose',{textDocument:{uri}});
    diagnostics.delete(doc.uri);
  }
  fail(error) {
    if (this.closed) return;
    this.stop();
    log.appendLine(error.message);
    window.showErrorMessage('TGE: '+error.message+'. Check tge.executable, then run TGE: Restart Language Server.');
  }
  stop() {
    if(this.closed)return;
    this.closed=true;
    for(const t of this.timers.values())clearTimeout(t);
    for(const finish of this.pending.values())finish(null);
    this.pending.clear();this.proc.kill();
    diagnostics.clear();
  }
}
async function query(doc,method,params,token) {
  const s=session, version=doc.version;
  if (!s || token.isCancellationRequested) return null;
  for(const other of workspace.textDocuments)if(other!==doc && s.timers.has(other.uri.toString()))s.sync(other);
  if(!s.sync(doc))return null;
  const result=await s.request('textDocument/'+method,{textDocument:identity(doc),...params});
  return s===session && !token.isCancellationRequested && doc.version===version ? result : null;
}
function restart(){
  session?.stop();
  try {
    session=new Session(workspace.getConfiguration('tge').get('executable','tge.exe'));
    session.init().catch(e=>session?.fail(e));
  } catch(e) {window.showErrorMessage('TGE: '+e.message);}
}
exports.activate=context=>{
  log=window.createOutputChannel('TGE');
  diagnostics=languages.createDiagnosticCollection('tge');
  context.subscriptions.push(log,diagnostics,
    commands.registerCommand('tge.restart',restart),
    workspace.onDidChangeConfiguration(e=>{if(e.affectsConfiguration('tge.executable'))restart();}),
    workspace.onDidOpenTextDocument(d=>session?.sync(d)),
    workspace.onDidChangeTextDocument(e=>session?.changed(e.document)),
    workspace.onDidCloseTextDocument(d=>session?.closeDoc(d)),
    workspace.onDidSaveTextDocument(d=>{
      if(session?.sync(d))session.send('textDocument/didSave',{textDocument:identity(d)});
    }),
    languages.registerCompletionItemProvider(selector,{async provideCompletionItems(d,p,t){
      const r=await query(d,'completion',{position:position(p)},t);
      const k=vscode.CompletionItemKind;
      return r?.map(x=>new vscode.CompletionItem(x.label,({3:k.Function,5:k.Field,6:k.Variable,14:k.Keyword,21:k.Constant})[x.kind] ?? k.Text));
    }},'.','>'),
    languages.registerDefinitionProvider(selector,{async provideDefinition(d,p,t){
      const r=await query(d,'definition',{position:position(p)},t);
      if(r)return new vscode.Location(vscode.Uri.parse(r.uri),range(r.range));
    }}),
    languages.registerHoverProvider(selector,{async provideHover(d,p,t){
      const r=await query(d,'hover',{position:position(p)},t);
      if(r)return new vscode.Hover(new vscode.MarkdownString().appendCodeblock(r.contents.value,'c'));
    }}),
    languages.registerSignatureHelpProvider(selector,{async provideSignatureHelp(d,p,t){
      const r=await query(d,'signatureHelp',{position:position(p)},t);
      if(!r)return;
      const h=new vscode.SignatureHelp();
      h.activeParameter=r.activeParameter;h.activeSignature=0;
      h.signatures=r.signatures.map(s=>{
        const info=new vscode.SignatureInformation(s.label);
        info.parameters=s.parameters.map(x=>new vscode.ParameterInformation(x.label));return info;
      });
      return h;
    }},'(',','),
    languages.registerDocumentFormattingEditProvider(selector,{async provideDocumentFormattingEdits(d,options,t){
      const external=workspace.getConfiguration('tge').get('clangFormatPath','');
      const label=external?'clang-format':'TGE';
      try {
        const edits=external?await formatWithClang(d,external,t):
          (await query(d,'formatting',{options:{...options,tabSize:2,insertSpaces:true}},t))?.map(e=>vscode.TextEdit.replace(range(e.range),e.newText));
        log.appendLine(label+' '+d.uri+' '+(!edits?'整形未完了':edits.length?'整形結果あり':'変更なし'));
        return edits;
      } catch(e) {
        log.appendLine(label+' '+e.message);
        window.showErrorMessage(label+' 整形エラー '+e.message);
      }
    }}));
  restart();
};
exports.deactivate=()=>session?.stop();
