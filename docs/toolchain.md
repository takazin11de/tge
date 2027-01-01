# ビルドとコマンドリファレンス

[概要](../README.md) · [資料一覧](README.md)

コマンドはリポジトリのルートで実行します。

## ビルド

Windows x64 の MSYS2 UCRT64 環境で、Clang、GNU Make（mingw32-make）、UCRT の開発環境を用意してください。検証には Python 3 も使用します。リポジトリのルートで実行します。

```sh
mingw32-make
./tge.exe --version
mingw32-make verify
```

生成される本体はルートの `tge.exe` です。別の場所に配置する際は、同じ階層に `include/` と `lib/` を置いてください。通常の使用に Python は不要です。

## インストールと検索パス

Windows では `tge.exe` と同じフォルダに `include` と `lib` を配置し、そのフォルダを PATH に追加してください。初期ビルド版・セルフホスティング版ともに実行ファイルの絶対パスから標準の検索先を決定します。カレントディレクトリを変更しても `tge cc main.c -o main.exe` でコンパイルできます。追加の検索先は従来どおり `-I`、`-L` で指定できます。

## 最初のプログラム

以下はプロジェクトのルートから Windows のコマンドプロンプトで実行する例です。

```bat
tge cc -fhosted examples\hello.c -o hello.exe
hello.exe
```

### コマンド一覧

| コマンド | 入力 | 出力・処理 |
|---|---|---|
| `tge cc` | C、オブジェクト、ライブラリ | 実行ファイル。単一の C 入力と `-c` でオブジェクト |
| `tge cprep` | C | 前処理済みテキスト。既定は標準出力 |
| `tge cfront` | C または前処理済みの .i | TGE のバイナリ IR（.ir） |
| `tge genobj` | .ir | Windows x64 COFF（.o または .obj） |
| `tge link` | .o、.obj、.a、.lib、.res | PE32+ 実行ファイル |
| `tge windres` | .rc | Windows リソース（.res） |
| `tge gendef` | DLL | エクスポート定義（.def） |
| `tge imports` | EXE または DLL | インポート一覧。JSON 出力も可能 |
| `tge def2lib` | .def | DLL インポートライブラリ（.a） |
| `tge archive` | 1個以上の .o、.obj | 静的ライブラリ（.a、.lib） |
| `tge strip` | TGE 生成の EXE | COFF シンボル表を除いた別ファイル |
| `tge clsp` | 標準入出力 | C 言語サーバー |
| `tge cformat` | C ソース | 整形結果 |

各処理には上記の正式なサブコマンドを指定してください。コマンドの省略や旧版の短縮名には対応していません。

### 段階ごとのビルド

```bat
tge cprep examples\example.c -o example.i
tge cfront example.i -o example.ir
tge genobj example.ir -o example.o
tge cc -c examples\fact.c -o fact.o
tge archive -o libfact.a fact.o
tge windres examples\example.rc -o example.res
tge link example.o libfact.a example.res -o app.exe
app.exe
echo %errorlevel%
```

終了コードは 42 です。通常は `tge cc examples\example.c examples\fact.c -rc examples\example.rc -o app.exe` で同じ処理を一括実行できます。中間ファイルの保存は不要です。差分ビルドの例は `mingw32-make split` と `mingw32-make static` です。

### DLL と実行ファイル

```bat
tge gendef "%SystemRoot%\System32\kernel32.dll" -o kernel32.def
tge def2lib kernel32.def -o libkernel32.a
tge imports hello.exe
tge imports hello.exe --json -o imports.json
tge strip hello.exe -o hello-small.exe
```

`archive` と `def2lib` はどちらも .a を出力します。`archive` はオブジェクトを格納し、`def2lib` は DLL を参照するためのインポート情報を格納します。

## オプションと制限

- `tge cc --help` と `tge link --help` で個別のオプションを表示します。ヘッダーは `-I`、ライブラリは `-L` と `-l`、GUI は `-mwindows`、シンボルの省略は `-s` です。
- 既定の `-ffreestanding` と、UCRT 起動を使う `-fhosted` を選べます。C23 の一部機能は未実装です。ホストモードを分割工程で使う場合は `cprep` と `cfront` の両方に指定してください。
- `cfront` は1ファイルずつ処理します。IR は同一バージョンの TGE 用です。テキストでの確認には `tge cc -ir source.c` を使用します。
- TLS の配置には TGE 固有の COFF メタデータを使用します。リンクには同じ版の `tge link` または `tge cc` を使用してください。
- リンカーは TGE の対応 COFF 形式を対象とします。任意の他社製オブジェクトや MSVC ライブラリを扱う機能はありません。静的ライブラリは GNU/SysV ar 形式です。
- リソースは数値 ID と数値タイプを持つ形式に対応します。対応するスクリプトの範囲は [設計メモ](architecture.md) に記載しています。
- ソース版にはビルド済みの実行ファイルを含みません。

## GCC 互換のリンクオプション

```sh
tge cc -O2 -ffunction-sections -fdata-sections -c sample.c -o sample.o
tge archive -o libsample.a sample.o
tge cc -O2 main.c libsample.a -Wl,--gc-sections -o main.exe
```

TGE は関数・データごとの情報を独自に記録します。-ffunction-sections と -fdata-sections は互換性のために受け付け、COFF のセクション構成は変えません。未使用部分の除去にはリンク時に --gc-sections または -Wl,--gc-sections を指定します。make selfhost と make selfhost-verify では Stage 2・3 の tge.exe に --gc-sections を適用します。

## Windows x64 DLL とコマンドラインマクロ

同梱の examples/dll_imports を使い、プロジェクトのルートで実行します。

```sh
tge cc -O2 -shared -DBUILD_DLL -DSTART=100 examples/dll_imports/sample.c -o sample.dll
tge cc -O2 examples/dll_imports/main.c libsample.a -o main.exe
./main.exe
```

main.exe の終了コードは 42 です。sample.dll と main.exe は同じ場所に置いてください。
ヘッダーは BUILD_DLL で公開側の __declspec(dllexport) と利用側の __declspec(dllimport) を切り替えます。
通常のグローバル変数は初期値あり・なしの両方に対応します。インポート変数には dllimport を指定してください。関数の直接呼び出しでは dllimport を指定すると IAT 経由の間接 CALL を生成します。

- cc、cprep、cfront は -DNAME、-DNAME=value、-UNAME を指定順に各翻訳単位に適用します。値の省略時は 1 です。関数形式は MSYS2 で `'-DTWICE(x)=((x)+(x))'` のように引用します。
- cc と link の -shared は DLL と同じ場所に lib名前.a を作成します。--out-implib=custom.a で指定、--no-implib で抑止できます。既定名が既存の静的ライブラリと衝突する場合は別名を指定してください。
- dllexport と --export=name の指定をまとめて公開します。両方とも省略した場合は直接入力された外部定義関数を自動公開します。DllMain は任意です。分割コンパイルでは DLL 側の -c にも -DBUILD_DLL を付けてください。
- 対応する DLL 属性はファイルスコープの関数と通常の変数用です。TLS 変数の公開、インポート変数のアドレスによる静的初期化、ELF 共有ライブラリには未対応です。
- Windows 実機の確認は make dll-test で実行します。

## ゼロ初期化領域と未使用部分の除去

通常の静的オブジェクトのうち、全バイトがゼロで再配置の書き込み先にならないものは、自動的に PE と COFF の `.bss` に配置します。ファイルには領域の大きさを記録し、実行時にゼロで初期化します。必要な仮想メモリの量は変わりません。

```sh
tge cc -O2 --gc-sections main.c -o app.exe
tge cc -c module.c -o module.o
tge cc -c main.c -o main.o
tge link --gc-sections main.o module.o -o app.exe
```

`--gc-sections` は最終リンク時にエントリポイントから呼び出し、関数アドレス、データ参照、静的ポインタをたどって未使用の関数とデータを除去します。自己ビルドでは有効です。通常のリンクでは明示的に指定してください。単独のオブジェクトや静的ライブラリには、外部から参照される可能性のある定義を保持します。

- TLS のテンプレートと制御用データは保守的に保持します。古い形式でオブジェクト境界の情報がないデータも一括で処理します。
- ライブラリの選択、外部データの解決、重複定義の検査は除去前に行います。シンボル表を省く場合は `-s` も使用できます。
- IR と COFF に配置情報を追加しました。既存の生成物は同じ版で再構築してください。
- `python tests/sections.py` で直接生成、分割コンパイル、IR、静的ライブラリ、リソース付き PE を検査できます。


自己ビルド時は -mstack-reserve=16777216 でスタックを16 MiB予約します。通常の tge cc は従来通り1 MiBです。
