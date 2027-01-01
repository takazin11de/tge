# TGE 0.50 のエディター連携

[設定リファレンスと整形前後の比較](editor-settings.md) では、補完・診断・整形の全設定を一覧で確認できます。

## 起動

LSP クライアントの実行コマンドを `tge`、引数を `["clsp"]`、通信方式を標準入出力、対象言語を C に設定します。パスに空白がある場合も引数は別々に指定します。標準ヘッダーを使う場合は配布物の `include` を tge.exe と同じディレクトリに置きます。LLVM、clangd、Python は実行時に不要です。

```sh
tge clsp --stdio
```

JSON-RPC 2.0 の Content-Length フレームを使います。コンソールから直接起動するとメッセージを待ちます。同じファイルに別の C 言語サーバーが接続されると、診断や補完が重複することがあります。

## 対応範囲

- initialize、initialized、shutdown、exit。位置は UTF-16 コード単位で扱います。
- didOpen、didChange（全文および範囲指定）、didClose。開いているファイルを URI ごとに保管します。
- publishDiagnostics。変更のたびに同じ TGE の子プロセスで未保存の本文を構文・意味解析します。ディスク上の元ファイルを変更しません。開いているヘッダーは未保存の内容を優先します。Windows では他の開いている文書の転送を合計4 MBまでに制限します。参照元の再解析は参照元を編集または保存したときに行います。最初の致命的エラーでその回の解析を終了します。マクロ展開位置やヘッダー内のエラーは位置が概算になる場合があります。
- completion。C のキーワード、現在の文書の宣言とマクロ、ローカル・プロジェクト・同梱ヘッダーの関数とマクロを候補にします。ヘッダー探索は間接参照を含めて最大32ファイル、合計1 MB、候補パス256件までです。`.` と `->` の直後では解析用コピーに印を挿入し、TGE が解決した構造体・共用体のメンバーを候補にします。カーソルより前に致命的な構文エラーがある場合は候補が得られないことがあります。
- hover、definition。現在の文書とインクルード先の宣言を字句から推定します。同名宣言の厳密な区別、プロジェクト全体の索引には未対応です。
- signatureHelp。関数名に続く `(` と `,` で引数情報を返します。入れ子の呼び出しを区別します。関数ポインター経由の呼び出しや複雑な宣言には制限があります。
- formatting。CLI と同じ整形処理を使い、変更があれば全文置換の TextEdit を返します。設定ファイルの指定はエディターの tabSize と insertSpaces より優先します。

診断の既定はホスト環境と `-Wall` です。ソースのディレクトリから親に向かい、各階層で `compile_commands.json`、`build/compile_commands.json`、`compile_flags.txt` の順に探します。データベースは最大4 MBで、`file` が一致した最初の行から `arguments` または `command` を読み、相対パスを `directory` 基準で解決します。コマンドは実行しません。シェル変数や応答ファイルの展開は行いません。共通設定には `compile_flags.txt` を利用できます。1行に1引数を指定してください。

```text
-Iinclude
-DPROJECT_ID=7
-UDEBUG
-Wextra
```

相対インクルードパスは設定ファイル基準です。診断用に -I、-D、-U、-Wall、-Wextra、-Wformat、-Werror、-Wno-unused-variable、-ffreestanding、-fhosted を認識します。未対応の引数は無視します。データベースの -isystem と -iquote は通常の -I として扱います。.clangd には未対応です。

## コード整形

```sh
tge cformat main.c
tge cformat -i main.c util.c
tge cformat --check main.c
tge cformat --dry-run --Werror main.c
tge cformat --style=LLVM main.c
tge cformat --style=file:custom.yaml main.c
tge cformat --assume-filename=src/main.c < input.c
```

無指定では標準入力を読みます。通常の出力先は標準出力です。-i では同じフォルダーに .tge-format.tmp を接尾辞とするファイルを排他作成し、書き込み完了後に置き換えます。--check は --dry-run --Werror の別名です。整形が必要なら終了コード 1、オプションや入出力のエラーは 2 です。

既定で入力ファイルのディレクトリと親を検索し、.tge-c-format の対応項目を読みます。指定例は次のとおりです。

```yaml
BasedOnStyle: LLVM
IndentWidth: 2
TabWidth: 2
UseTab: Never
BreakBeforeBraces: Attach
SpaceBeforeParens: ControlStatements
```

- BasedOnStyle は LLVM、Google、Chromium、Mozilla、WebKit、Microsoft、GNU の簡易設定です。各プリセットは主に字下げと波括弧の設定を切り替えます。
- IndentWidth は 1～16、UseTab は Never、Always、ForIndentation に対応します。
- BreakBeforeBraces は Attach、Allman、Linux、Stroustrup、SpaceBeforeParens は ControlStatements、Never、Always に対応します。
- PointerAlignment は Left、Right、Middle を基本型の宣言に適用します。ColumnLimit は引数、初期化子、二項演算子の位置で折り返し、ContinuationIndentWidth で継続行の字下げを指定できます。ColumnLimit の既定値は 0（折り返しなし）です。SpaceBeforeAssignmentOperators は true / false、SortIncludes は Never / false のみです。
- 設定は単純なキーと値に限ります。一般の YAML、include の並べ替えには対応しません。未対応の設定キーでは整形を中止します。
- 文字列、コメント、プリプロセッサ行を保持し、整形前後の字句を照合します。マクロの文字列化や __LINE__ など空白・行番号に依存する処理には注意し、最初に差分を確認してください。

入力は UTF-8 を想定しています。整形と診断は本文4 MB、LSP は1メッセージ8 MBまでです。Windows のパスには従来の ANSI API を使用します。環境のコードページで扱えない名前には制限があります。

## 検証

`python tests/editor/editor_protocol.py` は標準入出力で実際のプロセスと通信し、未保存文書の診断、UTF-16 の差分変更、補完、ホバー、定義位置、整形、設定、ファイル保護、終了処理を検査します。

`python tests/editor/editor_navigation.py` は未保存ヘッダー、プロジェクト設定、メンバー補完、引数情報と整形の再適用を検査します。

## Visual Studio Code

拡張機能 は整形時にスペース2個を指定します。開始ブレースの既定は Attach です。行末コメントやプリプロセッサ行の直後は改行を維持します。プロジェクトの .tge-c-format の指定を優先します。

[拡張機能の導入と設定](../editors/vscode/README.md) を参照してください。`python tools/package_vscode.py` で VSIX を再作成できます。Node.js がある環境では `node tests/editor/vscode.js` で VS Code API の代替実装を介して実際の TGE と通信できます。

## 動作確認

使用するコマンドは tge clsp と tge cformat です。設定ファイルは .tge-c-format です。ソースの examples/.tge-c-format をプロジェクト直下にコピーできます。

C モードで #include "local.h" や #include <stdio.h> のファイル名にカーソルを置いて F12 を押します。引用符の場合はソースの隣、続いて両形式ともプロジェクトの -I と TGE の include を検索します。マクロで指定したファイル名は対象外です。

Shift+Alt+F の実行後、出力パネルの TGE で整形結果を確認できます。内蔵版では TabWidth、MaxEmptyLinesToKeep、DisableFormat、SpacesInSquareBrackets、AllowShortBlocksOnASingleLine（Never / Empty）にも対応します。

VS Code で clang-format 本体の挙動が必要なら、ユーザー設定の tge.clangFormatPath にインストール済みの実行ファイルの絶対パスを指定します。最寄りの .tge-c-format を明示的に渡し、見つからない場合は LLVM を使います。この設定は VS Code の文書整形専用です。空文字列に戻せば外部依存はありません。

## 内蔵版の整形

examples/.tge-c-format を対象プロジェクトの直下にコピーしてください。保存前に tge cformat main.c で確認できます。短い関数を複数行のままにする場合は AllowShortFunctionsOnASingleLine を None にします。

- IndentWidth と TabWidth は別々に指定します。UseTab の Always は整列にもタブを使い、ForIndentation は基本の字下げに限定します。ForContinuationAndIndentation と AlignWithSpaces は同じ簡易処理です。
- BreakBeforeBraces の Linux は関数とファイル直下の型定義で改行します。Stroustrup は関数と else の前で改行します。
- SpaceAfterCStyleCast、SpaceBeforeAssignmentOperators は真偽値です。BreakBeforeBinaryOperators は None、NonAssignment、All に対応します。
- DerivePointerAlignment は宣言の左右の空白から推定し、同数なら PointerAlignment を使います。
- AlignAfterOpenBracket は Align、DontAlign、AlwaysBreak、BlockIndent に対応します。BinPackArguments と BinPackParameters が false の場合、折り返すリストを原則1行1項目にします。
- Cpp11BracedListStyle が false のときは初期化子の内側に空白を置きます。末尾カンマ付きの初期化子は複数行になります。SpaceBeforeCpp11BracedList は複合リテラルの開始波括弧の前に適用します。
- AllowShortFunctionsOnASingleLine は None、Empty、All に対応します。All は空または単純な1文で行幅に収まる関数が対象です。既定値は None です。C 向けに Inline は Empty、InlineOnly は None として扱います。

Clang との完全一致は保証しません。型名と単項演算子の判定は字句に基づきます。複雑な宣言、マクロ、非ASCII文字の表示幅、深い入れ子、長い文字列で差が出ます。ColumnLimit は目安です。コメントとプリプロセッサ行を保護し、字句が変化した場合は書き込みを中止します。テストは python tests/editor/editor_layout.py で実行できます。
