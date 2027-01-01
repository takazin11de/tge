"""C formatting regression cases. Exercise config lookup and idempotence."""
import subprocess,sys,tempfile
from pathlib import Path
exe=Path(sys.argv[1] if len(sys.argv)>1 else 'tge.exe').resolve()
with tempfile.TemporaryDirectory() as tmp:
    cfg=Path(tmp)/'.tge-c-format'
    def check(src,expected,**settings):
        cfg.write_text('BasedOnStyle: LLVM\n'+''.join(f'{k}: {v}\n' for k,v in settings.items()))
        def fmt(data):
            return subprocess.check_output([exe,'cformat'],input=data,cwd=tmp,timeout=10)
        a=fmt(src.encode())
        assert a==(expected+'\n').encode(),(settings,a,expected)
        assert fmt(a)==a,(settings,a,fmt(a))
    check('int f(){return 1;}','int f() {\n\t  return 1;\n}',IndentWidth=6,TabWidth=4,UseTab='ForIndentation')
    check('int f(){if(x){a();}}','int f()\n{\n  if (x) {\n    a();\n  }\n}',BreakBeforeBraces='Linux')
    check('int *p=&value;int v=*p*-b+x++;','int *p= &value;\nint v= *p * -b + x++;',SpaceBeforeAssignmentOperators='false')
    check('int **p;int (*fp)(int);','int** p;\nint (*fp)(int);',PointerAlignment='Left')
    check('char *p;','char * p;',PointerAlignment='Middle')
    check('int a=(int)x;','int a = (int) x;',SpaceAfterCStyleCast='true')
    check('int f(){return alpha+beta*gamma;}','int f() {\n  return alpha\n      + beta * gamma;\n}',ColumnLimit=22,BreakBeforeBinaryOperators='NonAssignment')
    check('void f(){call(alpha,beta,gamma);}','void f() {\n  call(alpha,\n       beta,\n       gamma);\n}',ColumnLimit=20,AlignAfterOpenBracket='Align',BinPackArguments='false')
    check('int foo(int alpha,int beta,int gamma);','int foo(\n    int alpha,\n    int beta,\n    int gamma\n);',ColumnLimit=24,AlignAfterOpenBracket='BlockIndent',BinPackParameters='false')
    check('struct A a={.p={.x=1,.y=2},.z=3};','struct A a = {\n  .p = {.x = 1, .y = 2},\n  .z = 3\n};',ColumnLimit=24)
    check('struct P p={.x=1,.y=2};','struct P p = { .x = 1, .y = 2 };',Cpp11BracedListStyle='false')
    check('int f(int x)\n{\nreturn x+1;\n}','int f(int x) { return x + 1; }',AllowShortFunctionsOnASingleLine='All',ColumnLimit=40)
    check('int f(int x){return x+1;}','int f(int x) {\n  return x + 1;\n}',AllowShortFunctionsOnASingleLine='All',ColumnLimit=20)
    check('void f(){}','void f() {}',AllowShortFunctionsOnASingleLine='Empty')
print('TGE C layout: 14 formatting and repeat-format checks passed')
