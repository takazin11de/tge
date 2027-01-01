# サンプル

[ビルド](../README.md) 後、プロジェクトのルートから実行します。

| サンプル | 内容 | コマンド |
| --- | --- | --- |
| [hello.c](hello.c) | 標準出力 | `./tge.exe cc -fhosted examples/hello.c -o hello.exe` |
| [enum-demo.c](enum-demo.c) | 列挙型と依存ファイル | `mingw32-make check` |
| [threads.c](threads.c) | スレッド | `./tge.exe cc -fhosted examples/threads.c -o threads.exe` |
| [Makefile.split](Makefile.split) | 複数のソースを個別にコンパイル | `mingw32-make split` |
| [Makefile.static](Makefile.static) | 静的ライブラリを作成してリンク | `mingw32-make static` |
| [dll_imports](dll_imports/) | DLL から関数と変数をインポート | [ビルド手順](../docs/toolchain.md) |

[.tge-c-format](.tge-c-format) はインデントをスペース2個にする設定例です。プロジェクトのルートにコピーすると、その配下のファイルに適用できます。
