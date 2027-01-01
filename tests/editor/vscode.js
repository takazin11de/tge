// Node smoke test using a small VS Code API stand-in and a real TGE server.
const assert=require('node:assert/strict');
const fs=require('node:fs'), os=require('node:os'), path=require('node:path');
const {pathToFileURL}=require('node:url');
const root=fs.mkdtempSync(path.join(os.tmpdir(),'editor test '));
const exe=path.resolve(process.argv[2]||'tge.exe');
const uri=pathToFileURL(path.join(root,'main.c'));
let text='int blend(int a,int b){return a+b;}\nint f(void){int value=2;return blend(value,3);}';
const doc={uri,languageId:'c',version:1,getText:()=>text};
const events={},providers={};
let diagnosed=false;
const noop=()=>{};
const workspace={
  textDocuments:[doc],workspaceFolders:[],getConfiguration:()=>({get:(k,d)=>k==='executable'?exe:d}),
  onDidChangeConfiguration:noop,onDidOpenTextDocument:noop,onDidSaveTextDocument:noop,
  onDidChangeTextDocument:f=>events.edit=f,onDidCloseTextDocument:f=>events.close=f
};
const languages={match:()=>1,createDiagnosticCollection:()=>({clear:noop,delete:noop,set:(uri,d)=>{diagnosed=d;}})};
for(const kind of ['CompletionItem','Hover','Definition','SignatureHelp','DocumentFormattingEdit'])
  languages['register'+kind+'Provider']=(s,p)=>providers[kind]=p;
class Item {constructor(label){this.label=label;}}
const api={workspace,languages,commands:{registerCommand:noop},Uri:{parse:s=>s},
  window:{createOutputChannel:()=>({appendLine:console.log,append:console.log}),showErrorMessage:console.error},
  CompletionItemKind:{},CompletionItem:Item,Diagnostic:Item,Range:Item,SignatureInformation:Item,
  SignatureHelp:Item,ParameterInformation:Item,Location:Item,TextEdit:{replace:(r,s)=>s}};
const loader=require('node:module'), load=loader._load;
loader._load=function(name,...rest){return name==='vscode'?api:load.call(this,name,...rest);};
const ext=require('../../editors/vscode/extension');
loader._load=load;
async function waitFor(ok){
  for(let i=0;i<200;i++){if(ok())return;await new Promise(resolve=>setTimeout(resolve,50));}
  throw Error('Timeout');
}
(async()=>{
  ext.activate({subscriptions:[]});
  await waitFor(()=>diagnosed!==false);
  assert.equal(diagnosed.length,0);
  const pos={line:1,character:text.split('\n')[1].indexOf('value,')+2};
  const list=await providers.CompletionItem.provideCompletionItems(doc,pos,{});
  assert(list.some(x=>x.label==='value'));
  const h=await providers.SignatureHelp.provideSignatureHelp(doc,{...pos,character:pos.character+4},{});
  assert.equal(h.activeParameter,1);
  const edits=await providers.DocumentFormattingEdit.provideDocumentFormattingEdits(doc,{tabSize:4,insertSpaces:true},{});
  assert(edits[0].includes('\n  int value = 2;'));
  text='int f(int x)\n{\n\tif(x)\n\t{\n\t\treturn x;\n\t}\n\treturn 0;\n}';doc.version++;
  const nested=await providers.DocumentFormattingEdit.provideDocumentFormattingEdits(doc,{tabSize:4,insertSpaces:false},{});
  assert.equal(nested[0],'int f(int x) {\n  if (x) {\n    return x;\n  }\n  return 0;\n}\n');
  fs.writeFileSync(path.join(root,'.tge-c-format'),'AllowShortFunctionsOnASingleLine: All\nPointerAlignment: Left\n');
  text='int get(int *p){return *p;}';doc.version++;
  const short=await providers.DocumentFormattingEdit.provideDocumentFormattingEdits(doc,{tabSize:4,insertSpaces:false},{});
  assert.equal(short[0],'int get(int* p) { return *p; }\n');
  text='int bad=;';doc.version++;events.edit({document:doc});
  await waitFor(()=>diagnosed.length>0);
  events.close(doc);
  console.log('VS Code adapter and TGE server OK');
})().catch(e=>{console.error(e);process.exitCode=1;}).finally(()=>{
  ext.deactivate();fs.rmSync(root,{recursive:true,force:true});
});
