# テストの実行

リポジトリのルートで実行します。通常の検証は `mingw32-make verify` です。個別テストの実行前に `mingw32-make` で本体とランタイムを用意してください。

| 対象 | 入口 |
| --- | --- |
| 基本動作・コンパイルエラー | [test.cmd](test.cmd) と [fixtures](fixtures/)、[invalid](invalid/) |
| 全体の回帰検査 | [verify.cmd](verify.cmd) |
| C23 の言語仕様 | [c23](c23/README.md) · `python tests/c23/audit.py` |
| 最適化とコード生成 | [codegen](codegen/) · `python tests/codegen/ssa.py` |
| 言語サーバーと整形 | [editor](editor/) · `python tests/editor/editor_layout.py` |
| VS Code API の模擬テスト | `node tests/editor/vscode.js`（Node.js が必要） |
| GCC・Clang との比較 | [differential](differential/README.md) · `mingw32-make compare` |
| Windows API・ABI | `mingw32-make winabi` |
| DLL の入出力 | `mingw32-make dll-test` |

[セルフホスティングの検証方法](../docs/testing.md) も参照してください。
