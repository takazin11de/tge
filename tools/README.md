# 開発用ツール

リポジトリのルートで実行します。

- `python tools/package_vscode.py` で [拡張ソース](../editors/vscode/) からルートの `tge-c.vsix` を再生成します。
- `python tools/build_imports.py` で [エクスポート一覧](exports/) からインポートライブラリを生成します。
- `python tools/sdk/sdk26100.py --tge-only` で TGE のヘッダーを検査します。入力資料と監査用の基準データは [sdk](sdk/) に、実行結果は `build/sdk26100/` に置きます。
- `mingw32-make selfhost-verify` で [selfhost.py](selfhost.py) を実行し、コンパイラとランタイムの再現性を検証します。
- `python tools/check_project.py` でドキュメント内の相対リンク、テストの参照先、VSIX とソースの一致を確認します。
