# TGE 0.50｜コード補完・整形の設定リファレンス

この資料は TGE 0.50 と VS Code 拡張 TGE C 0.50.0 が対象です。内蔵版の既定値は同梱の設定例と異なります。たとえば、短い関数の1行化は既定で無効、設定例では有効です。

| やりたいこと | 編集するファイル |
| --- | --- |
| 使用する実行ファイルや診断の待ち時間を変える | VS Code のユーザー設定 `settings.json` |
| 保存時に C ファイルを整形する | ユーザー設定またはプロジェクトの `.vscode/settings.json` |
| ヘッダーやマクロを認識させる | `compile_flags.txt` または `compile_commands.json` |
| 字下げ・改行・空白をプロジェクトで共有する | `.tge-c-format` |

## 1. VS Code の設定

ユーザー設定の例です。パスは実際の配置先に合わせてください。既に設定がある場合は該当項目だけを追加します。

```json
{
  "tge.executable": "C:/dev/tge/tge.exe",
  "tge.clangFormatPath": "",
  "tge.diagnosticDelay": 250,
  "[c]": {
    "editor.defaultFormatter": "tge.tge-c",
    "editor.formatOnSave": true,
    "editor.tabSize": 2,
    "editor.insertSpaces": true,
    "editor.detectIndentation": false
  }
}
```

| 項目 | TGE 拡張の既定値 | 指定可能な値と効果 |
| --- | --- | --- |
| `tge.executable` | `"tge.exe"` | PATH 上の実行ファイル名、または絶対パス。相対パスは不可。ユーザー設定で指定 |
| `tge.clangFormatPath` | `""` | 空なら内蔵版。外部版を使う場合は clang-format の絶対パスをユーザー設定で指定 |
| `tge.diagnosticDelay` | `250` | 0～3000 ミリ秒。最後の編集から診断用に変更を送るまでの時間。補完要求時には必要な変更を先に送信 |
| `editor.defaultFormatter` | 拡張側の指定なし | C に TGE を使う場合は `"tge.tge-c"`。ほかの拡張の識別子も指定可能 |
| `editor.formatOnSave` | 拡張側の指定なし | `true` で保存時に整形、`false` で無効 |
| `editor.tabSize` | C では `2` | 正の整数。エディター上のタブ幅 |
| `editor.insertSpaces` | C では `true` | `true` で空白、`false` でタブを入力 |
| `editor.detectIndentation` | 拡張側の指定なし | `true` で既存の字下げを検出。入力時も設定値に固定したい場合は `false` |

拡張側の指定がない項目は VS Code 側の設定に従います。内蔵整形のリクエストには常に `tabSize=2`、`insertSpaces=true` を渡します。整形結果を変えるには `.tge-c-format` を編集してください。外部版は VS Code の文書整形だけに適用され、最寄りの `.tge-c-format` を明示的に渡します。ファイルがなければ LLVM を使います。外部版の対応項目はインストールした版に依存します。

## 2. コード補完・診断・定義ジャンプ

### 共通設定

プロジェクト直下の `compile_flags.txt` に1行1項目で書きます。次の例は `include/shape.h` を `#include <shape.h>` で参照し、`USE_SHAPE` を有効にします。

```text
-Iinclude
-DUSE_SHAPE=1
-UDEBUG
-Wextra
```

| 項目 | プロジェクト設定なしの状態 | 指定例と効果 |
| --- | --- | --- |
| `-I` | 追加パスなし | `-Iinclude`、`-Isrc/internal`。最大127件、記述順。相対パスは設定ファイルの場所が基準 |
| `-D` | 追加定義なし | `-DDEBUG` または `-DLEVEL=2`。診断・メンバー解析時にマクロを定義 |
| `-U` | 追加解除なし | `-UDEBUG` で定義を解除 |
| `-fhosted`、`-ffreestanding` | `-fhosted` | ホスト環境／フリースタンディング環境。両方ある場合は後の指定を使用 |
| `-Wall` | 有効 | 未使用変数、ゼロ除算、シフト回数、書式の警告 |
| `-Wextra` | 無効 | 名前の隠蔽と符号の異なる比較の警告 |
| `-Wformat` | `-Wall` により有効 | 書式と引数の検査 |
| `-Wno-unused-variable` | 無効 | 未使用変数の警告を抑制。後から `-Wall` を指定すると再び有効 |
| `-Werror` | 無効 | 警告をエラーとして扱う |
| `-w` | 無効 | 警告を抑制 |

ここでの既定値は言語サーバーの解析用です。設定ファイルを置いても通常の `tge cc` の引数には追加されません。未対応の解析用引数は無視されます。

### ファイル別の設定

`compile_commands.json` の例です。空白を含むパスは `arguments` 配列の1要素として指定できます。

```json
[
  {
    "directory": "C:/dev/demo",
    "file": "src/main.c",
    "arguments": ["tge", "cc", "-I", "my includes", "-DDEBUG", "-c", "src/main.c"]
  }
]
```

開いたファイルのフォルダーから親へ、各階層で次の順に探索します。

1. `compile_commands.json`
2. `build/compile_commands.json`
3. `compile_flags.txt`

データベースでは対象の `file` と一致する最初の行を採用し、一致しなければ次の候補へ進みます。最初に採用した設定だけが有効です。親の設定や別のファイルとは合算しません。

- `directory` は省略時にデータベースの所在フォルダー。相対指定も同じ場所が基準です。`file` と `-I` は解決後の `directory` が基準です。
- `arguments` があれば優先し、なければ文字列の `command` を解析します。コマンドは実行しません。データベース内の `-isystem` と `-iquote` はパスを次の引数に分けると通常の `-I` として扱います。
- データベースの読込上限は4,000,000バイト、共通設定は65,536バイトです。

### 補完の動作例

`include/shape.h` に次の宣言を保存します。

```c
typedef struct Shape {
  int width;
  int height;
} Shape;
```

`src/main.c` で次のように入力します。

```c
#include <shape.h>

int area(Shape *p) {
  return p->width * p->height;
}
```

`-Iinclude` を設定すると、上記の構成で `shape.h` が検索対象になります。ファイル名の上で F12 を押すとヘッダーを開けます。`p->` の直後では `width` と `height`、`p->h` まで入力すると `height` が候補になります。構造体の値には `.` を使います。

引用符形式は開いているソースの隣を先に探し、続いて両形式とも追加パスと TGE 同梱の `include/` を探します。通常の候補収集は字句ベースのため、条件付きコンパイルで無効な宣言も候補に出ることがあります。メンバー補完は解析結果を使うため、手前の構文エラーで候補が出ない場合があります。

## 3. 内蔵フォーマッターの全設定

入力ファイルのフォルダーから親に向けて最初に見つかる `.tge-c-format` を使います。親との合算はしません。ファイルは最大65,536バイトです。単純なキーと値を1行ずつ書き、コメントは `#` で始めます。未知のキーや未対応の値があると整形を中止します。一般の YAML の入れ子や配列には対応しません。

`BasedOnStyle` は読み込んだ時点で全項目を初期化するため、先頭に書いてください。以下は CLI で設定がないときの標準値です。数値は10進整数、真偽値は小文字の `true` または `false` を使います。

### 基本と字下げ

| キー | 既定値 | 指定可能な値と効果 |
| --- | --- | --- |
| `BasedOnStyle` | `LLVM` 相当 | `LLVM`、`Google`、`Chromium`、`Mozilla`、`GNU` は同じ簡易設定。`WebKit` は幅4、`Microsoft` は幅4と Allman。すべて小文字の表記も可 |
| `Language` | 未指定 | `C`、`Cpp`。互換用の指定で整形規則は共通 |
| `DisableFormat` | `false` | `true` なら入力をそのまま返す |
| `IndentWidth` | `2` | 1～16。ブロック1段分の桁数 |
| `TabWidth` | `8` | 1～99。タブ1個の桁数。VS Code の内蔵整形ではプリセットを指定しないと初期値は2 |
| `UseTab` | `Never` | `Never`／`false` は空白。`Always`／`true` は整列にもタブを使用。`ForIndentation` は基本の字下げのみ。`ForContinuationAndIndentation` と `AlignWithSpaces` は引数の位置合わせ部分を空白にする簡易処理 |
| `ContinuationIndentWidth` | `4` | 0～32。折り返した行の追加字下げ |
| `MaxEmptyLinesToKeep` | `1` | 0～99。改行する箇所で保持する連続空行の上限 |
| `SortIncludes` | `Never` | `Never`、`false` のみ。インクルード順は維持 |

### ブレース・短い関数・初期化子

| キー | 既定値 | 指定可能な値と効果 |
| --- | --- | --- |
| `BreakBeforeBraces` | `Attach` | `Attach` は行末、`Allman` は次行。`Linux` は関数とファイル直下の型定義で改行。`Stroustrup` は関数と `else` の前で改行 |
| `AllowShortFunctionsOnASingleLine` | `None` | `None`／`false`／`InlineOnly` は複数行。`Empty`／`Inline` は空の関数のみ。`All`／`true` は行幅に収まる空または単純な1文の関数を1行化 |
| `AllowShortBlocksOnASingleLine` | `Never` | `Never`／`false` は複数行、`Empty` は空ブロックを1行化 |
| `Cpp11BracedListStyle` | `true` | `true` は初期化子の内側を詰め、`false` は空白を入れる。C の初期化にも適用 |
| `SpaceBeforeCpp11BracedList` | `false` | `true` は複合リテラルの型と開始ブレースの間に空白を挿入 |

### 空白とポインター

| キー | 既定値 | 指定可能な値と効果 |
| --- | --- | --- |
| `SpaceBeforeParens` | `ControlStatements` | `ControlStatements` は `if`、`for`、`while`、`switch` で空白。`Always` は関数名の後にも空白。`Never` は制御文でも詰める |
| `SpaceBeforeAssignmentOperators` | `true` | `false` で `=` や `+=` の直前を詰める。直後の空白は維持 |
| `SpaceAfterCStyleCast` | `false` | `true` で認識したキャストの後に空白 |
| `SpacesInSquareBrackets` | `false` | `true` で添字の内側に空白。空の `[]` は除外 |
| `PointerAlignment` | `Right` | `Left` は `int* p`、`Right` は `int *p`、`Middle` は `int * p` |
| `DerivePointerAlignment` | `false` | `true` なら入力の宣言から左右を推定。同数の場合は `PointerAlignment` を使用 |

### 折り返しと引数

| キー | 既定値 | 指定可能な値と効果 |
| --- | --- | --- |
| `ColumnLimit` | `0` | 0～99999。0は幅による自動折り返しを無効化。ブロックの改行などは引き続き行う |
| `AlignAfterOpenBracket` | `DontAlign` | `Align`／`true` は開き括弧の直後に整列。`DontAlign`／`false` は継続幅を使用。`AlwaysBreak` は折り返す場合に開き括弧直後でも改行。`BlockIndent` は閉じ括弧の前でも改行 |
| `BinPackArguments` | `true` | 関数呼び出し用。`true` は収まる引数を同じ行に置き、`false` は折り返すときに原則1行1引数 |
| `BinPackParameters` | `true` | 関数宣言・定義用。`BinPack`／`true` は同じ行に詰める。`OnePerLine`／`false` は折り返すときに1行1引数。`AlwaysOnePerLine` は幅に収まっても分割 |
| `BreakBeforeBinaryOperators` | `None` | `None` は演算子の後、`NonAssignment` は代入以外の演算子の前、`All` は代入を含め演算子の前で折り返す |

行幅は目安です。文字列、コメント、プリプロセッサ指令、長い識別子は幅を超える場合があります。日本語を含む行ではバイト数と画面上の桁数が異なります。型名や複雑な宣言の推定も含め、clang-format とは出力が異なる場合があります。

## 4. 整形前後の比較

各例は独立しています。入力の下に設定別の出力を並べています。各設定は `BasedOnStyle: LLVM` の後に指定します。

### 字下げとブレース

整形前

```c
int f(int x)
{
	if(x){return x;}else{return 0;}
}
```

整形後（`IndentWidth: 2`、`BreakBeforeBraces: Attach`）

```c
int f(int x) {
  if (x) {
    return x;
  } else {
    return 0;
  }
}
```

整形後（`IndentWidth: 4`、`BreakBeforeBraces: Allman`）

```c
int f(int x)
{
    if (x)
    {
        return x;
    }
    else
    {
        return 0;
    }
}
```

### ポインターの位置

整形前

```c
int*ptr;int value=*ptr*2;
```

整形後（`PointerAlignment: Right`）

```c
int *ptr;
int value = *ptr * 2;
```

整形後（`PointerAlignment: Left`）

```c
int* ptr;
int value = *ptr * 2;
```

整形後（`PointerAlignment: Middle`）

```c
int * ptr;
int value = *ptr * 2;
```

### 演算子・キャスト・添字

整形前

```c
int n=(int)arr[i]+1;
```

整形後（既定値）

```c
int n = (int)arr[i] + 1;
```

整形後（`SpaceBeforeAssignmentOperators: false`、`SpaceAfterCStyleCast: true`、`SpacesInSquareBrackets: true`）

```c
int n= (int) arr[ i ] + 1;
```

### 引数を開き括弧にそろえる

整形前

```c
void f(){call(alpha,beta,gamma);}
```

整形後（`ColumnLimit: 20`、`AlignAfterOpenBracket: Align`、`BinPackArguments: false`）

```c
void f() {
  call(alpha,
       beta,
       gamma);
}
```

整形後（`ColumnLimit: 20`、`AlignAfterOpenBracket: BlockIndent`、`BinPackArguments: false`）

```c
void f() {
  call(
      alpha,
      beta,
      gamma
  );
}
```

### 関数の仮引数を1行ずつ配置する

整形前

```c
int foo(int alpha,int beta,int gamma);
```

整形後（`ColumnLimit: 24`、`AlignAfterOpenBracket: BlockIndent`、`BinPackParameters: false`）

```c
int foo(
    int alpha,
    int beta,
    int gamma
);
```

### 二項演算子の改行位置

整形前

```c
int f(){return alpha+beta*gamma;}
```

整形後（`ColumnLimit: 22`、`BreakBeforeBinaryOperators: None`）

```c
int f() {
  return alpha +
      beta * gamma;
}
```

整形後（`ColumnLimit: 22`、`BreakBeforeBinaryOperators: NonAssignment`）

```c
int f() {
  return alpha
      + beta * gamma;
}
```

### 構造体の指定初期化子

整形前

```c
struct A a={.p={.x=1,.y=2},.z=3};
```

整形後（`ColumnLimit: 80`、`Cpp11BracedListStyle: false`）

```c
struct A a = { .p = { .x = 1, .y = 2 }, .z = 3 };
```

整形後（`ColumnLimit: 24`、`Cpp11BracedListStyle: true`）

```c
struct A a = {
  .p = {.x = 1, .y = 2},
  .z = 3
};
```

### 短い関数の1行化

整形前

```c
int f(int x){return x+1;}
```

整形後（`AllowShortFunctionsOnASingleLine: None`）

```c
int f(int x) {
  return x + 1;
}
```

整形後（`AllowShortFunctionsOnASingleLine: All`、`ColumnLimit: 80`）

```c
int f(int x) { return x + 1; }
```

整形後（`AllowShortFunctionsOnASingleLine: All`、`ColumnLimit: 20`）

```c
int f(int x) {
  return x + 1;
}
```

## 5. CLI で試す

```sh
tge cformat main.c
tge cformat --style="{IndentWidth: 2, BreakBeforeBraces: Attach}" main.c
tge cformat --style=file:examples/.tge-c-format main.c
tge cformat --check main.c
tge cformat -i main.c
```

| 指定 | 動作 |
| --- | --- |
| 指定なし | 入力ファイルを変更せず標準出力へ。ファイル省略または `-` で標準入力 |
| `--style=file` | 既定。入力ファイルの場所から設定を検索 |
| `--style=file:パス` | 指定した設定ファイルだけを読む |
| `--style=LLVM`、`--style="{...}"` | プリセットまたはインライン設定を直接使う |
| `--assume-filename=src/main.c` | 標準入力の検索起点を指定。省略時は `stdin.c` |
| `-i` | ファイルを上書き。標準入力や検査モードとは併用不可 |
| `--dry-run`、`-n` | 変更が必要なファイルを報告。差分だけでは失敗にしない |
| `--check` | `--dry-run -Werror` と同じ。整形が必要なら終了コード1 |
| `--` | 以後の引数をファイル名として解釈 |
| `--help`、`-h`、`--version` | ヘルプまたはバージョンを表示 |

正常終了は0です。設定・入出力エラーや安全に整形できない場合は2です。

## 6. 設定が反映されない場合

1. VS Code の言語モードが C で、信頼済みのフォルダーを開いていることを確認します。特に `.h` が C++ と判定される場合があります。
2. 「出力」パネルの「TGE」で実行パスと起動バージョンを確認します。必要に応じて `TGE: Restart Language Server` を実行します。
3. 補完が不足する場合は、解析対象のファイルに一致するデータベースの行と `-I` を確認します。設定変更後に参照元の C ファイルを編集または保存してください。
4. 整形は「ドキュメントのフォーマット方法」で TGE C を選択して試します。「変更なし」なら整形済みです。「整形未完了」なら直前のログや `tge cformat main.c` の診断を確認します。
5. 内蔵版を使う場合は `tge.clangFormatPath` を空にし、対象ソースに近い階層の `.tge-c-format` と `DisableFormat`、`// clang-format off` の範囲を確認します。
