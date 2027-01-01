# TGE の資料

[トップに戻る](../README.md)

## 利用する

- [ビルドとコマンド](toolchain.md) — インストール、分割コンパイル、静的ライブラリ、DLL、リソース
- [サンプル一覧](../examples/README.md) — 実行できる小さなプログラム
- [VS Code のセットアップ](../editors/vscode/README.md) · [言語サーバーとフォーマッター](editor.md)
- [補完と整形の設定一覧・比較例](editor-settings.md)
- [ランタイムと標準ライブラリ](runtime.md) · [128ビット整数](int128.md)

## 実装を調べる

- [内部構成](architecture.md) — フロントエンドからコード生成まで
- [最適化とコード生成](optimizations.md) — SSA、レジスタ割り当て、命令選択
- [Windows API と ABI](windows-abi.md) — 型、関数宣言、呼び出し規約

## 検証する

- [検証とセルフホスティング](testing.md) · [テスト一覧](../tests/README.md)
- [C23 の適合性検査](../tests/c23/README.md) · [GCC・Clang との比較](../tests/differential/README.md)
- [開発用ツール](../tools/README.md) · [変更を提案する](../CONTRIBUTING.md)
