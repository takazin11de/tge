# TGE C for Visual Studio Code

TGE 0.50 の tge.exe を使用して、C の診断、補完、ホバー、定義ジャンプ、関数の引数ヒント、ドキュメントの整形を提供します。コンパイラ本体は拡張機能に含まれません。

1. TGE をビルドし、tge.exe の隣に include と lib を置きます。
2. VS Code のコマンドパレットで「Extensions: Install from VSIX」を選び、tge-c.vsix を指定します。
3. PATH が VS Code に反映されていなければ、ユーザー設定で tge.executable に実行ファイルの絶対パスを設定します。
4. 信頼済みのフォルダーで .c を開きます。.h が C++ と判定された場合はステータスバーで言語モードを C に変更します。
5. 「Format Document With...」で TGE C を選択します。自動整形は既定で有効にしません。

整形時はスペース2個で字下げし、開始ブレースを前の行末に配置します。プロジェクトの .tge-c-format の指定が優先されます。

保存時に整形する場合のユーザー設定例

    {
      "tge.executable": "C:/dev/tge/tge.exe",
      "tge.diagnosticDelay": 250,
      "[c]": {
        "editor.defaultFormatter": "tge.tge-c",
        "editor.formatOnSave": true
      }
    }

設定を変更した後の再起動は「TGE: Restart Language Server」、ログは出力パネルの「TGE」です。既存の C/C++ 拡張と診断が重なる場合は、対象ワークスペースで利用する言語サーバーを一つに絞ってください。C++ は対象外です。

## 動作確認

使用するコマンドは tge clsp と tge cformat です。設定ファイルは .tge-c-format です。ソースの examples/.tge-c-format をプロジェクト直下にコピーできます。

C モードで #include "local.h" や #include <stdio.h> のファイル名にカーソルを置いて F12 を押します。引用符の場合はソースの隣、続いて両形式ともプロジェクトの -I と TGE の include を検索します。マクロで指定したファイル名は対象外です。

Shift+Alt+F の実行後、出力パネルの TGE で整形結果を確認できます。内蔵版では TabWidth、MaxEmptyLinesToKeep、DisableFormat、SpacesInSquareBrackets、AllowShortBlocksOnASingleLine（Never / Empty）にも対応します。

VS Code で clang-format 本体の挙動が必要なら、ユーザー設定の tge.clangFormatPath にインストール済みの実行ファイルの絶対パスを指定します。最寄りの .tge-c-format を明示的に渡し、見つからない場合は LLVM を使います。この設定は VS Code の文書整形専用です。空文字列に戻せば外部依存はありません。

詳しい設定一覧と整形前後の比較例は、ソース配布物の `docs/editor-settings.md` に収録しています。

## ライセンス

0条項BSDライセンス（SPDX 識別子 `0BSD`）で配布しています。
