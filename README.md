# TGE — Tiny Generator for Executables

[![GitHub Release](https://img.shields.io/github/v/release/takazin11de/tge)](https://github.com/takazin11de/tge/releases/latest)
[![License](https://img.shields.io/badge/license-0BSD-blue.svg)](LICENSE)

**[最新版をダウンロード](https://github.com/takazin11de/tge/releases/latest)**
・
[リリース一覧](https://github.com/takazin11de/tge/releases)

Windows x64 向けの C コンパイラと開発ツールです。コンパイル、COFF オブジェクトの生成、PE 実行ファイルや DLL のリンクを `tge.exe` から行えます。C23 の言語機能と標準ライブラリを実装し、コード補完や整形に使える言語サーバーも内蔵しています。

[使い方](docs/toolchain.md) · [サンプル](examples/README.md) · [VS Code](editors/vscode/README.md) · [検証](docs/testing.md) · [資料一覧](docs/README.md)

## ビルドして動かす

Windows x64 の MSYS2 UCRT64 で Clang、MinGW-w64 の開発環境、GNU Make を用意します。リポジトリのルートで次を実行してください。

```sh
mingw32-make
./tge.exe --version
./tge.exe cc -fhosted examples/hello.c -o hello.exe
./hello.exe
```

`Hello, TGE!` と表示されれば成功です。ビルドで `tge.exe` と `lib/libtgecrt.a` が生成されます。別の場所で使う場合は `tge.exe`、`include/`、`lib/` を同じディレクトリに置いてください。

## よく使うコマンド

| 目的 | 実行例 |
| --- | --- |
| 最適化してビルド | `./tge.exe cc -O2 -fhosted examples/hello.c -o hello.exe` |
| オブジェクトを生成 | `./tge.exe cc -c examples/fact.c -o fact.o` |
| 整形結果を表示 | `./tge.exe cformat examples/hello.c` |
| 言語サーバーを起動 | `./tge.exe clsp --stdio` |

VS Code では「VSIX からのインストール」で同梱の [tge-c.vsix](tge-c.vsix) を選び、ユーザー設定の `tge.executable` にビルドした実行ファイルの絶対パスを指定します。[整形設定の例](examples/.tge-c-format) も用意しています。

[補完・整形の設定リファレンス](docs/editor-settings.md) に既定値、指定できる値、整形前後の比較例を掲載しています。

## 対応範囲

ターゲットは Windows x64 です。C23 への完全準拠や clang-format と同一の整形結果は保証していません。詳細は [標準ライブラリ](docs/runtime.md)、[Windows API と ABI](docs/windows-abi.md)、[整形とエディター](docs/editor.md) を参照してください。

## 開発とテスト

検査には Python 3 を使用します。GCC と Clang の比較には両方のコンパイラが必要です。

```sh
mingw32-make verify
mingw32-make compare
mingw32-make selfhost-verify
```

| ディレクトリ | 内容 |
| --- | --- |
| [src](src/) | コンパイラ、リンカー、言語サーバーの実装 |
| [include](include/) · [lib](lib/) | 公開ヘッダーとリンク用ライブラリ |
| [runtime](runtime/) | ランタイムのソース |
| [examples](examples/) · [editors](editors/) | サンプルとエディター拡張 |
| [tests](tests/) · [tools](tools/) | 回帰テストと開発用ツール |
| [docs](docs/) | 使い方、実装の解説、検証方法 |

実装の入口は [内部構成](docs/architecture.md)、変更時の作業手順は [CONTRIBUTING.md](CONTRIBUTING.md) をご覧ください。

## ライセンス

TGE と同梱の VS Code 拡張は [0条項BSDライセンス（0BSD）](LICENSE) で配布しています。
