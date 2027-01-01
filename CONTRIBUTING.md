# 開発手順

Windows x64 の UCRT64 環境でリポジトリのルートから作業します。

1. `mingw32-make` で tge.exe と lib/libtgecrt.a をビルドします。
2. `python tests/stages.py` で公開コマンドの受け渡しを確認します。
3. `mingw32-make verify` で既存の言語、ABI、Windows API、COFF、ライブラリ、リソースのテストも実行します。
4. 問題を報告する際は、バージョン、コマンド、最小の入力、期待した動作、実際の診断を記載してください。

コンパイラ内部のヘッダーは src、利用者向けのヘッダーは include に置きます。lib のインポートライブラリは tools/exports から `python tools/build_imports.py` で再生成できます。テストの生成物は build 以下に置き、実行ファイルと個人の環境情報を含むログはコミットしないでください。

## 変更箇所と検証

- 言語仕様のケースは [tests/c23](tests/c23/README.md)、最適化の回帰テストは [tests/codegen](tests/codegen/)、言語サーバーと整形の検査は [tests/editor](tests/editor/) に置きます。
- 本体の変更時は `mingw32-make verify`、コード生成の変更時は `mingw32-make compare` と `mingw32-make selfhost-verify` も実行します。
- 拡張機能を変更したら `python tools/package_vscode.py` でルートの VSIX を更新してください。
- 公開前に `python tools/check_project.py` で文書リンク、検査スクリプトの参照先、VSIX とソースの一致を確認できます。

プルリクエストには、変更の目的、互換性への影響、テスト結果を記載してください。
