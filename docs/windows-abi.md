# Windows x64 API と ABI

対象は Windows 10/11 x64 のデスクトップアプリケーションです。Windows SDK の一部を TGE 用に宣言しています。x86、ARM64、Windows SDK 全体の互換性は検証対象外です。

| ヘッダー | DLL | 追加関数 | 主な用途 |
|---|---|---:|---|
| winhttp.h | winhttp | 19 | URL 分解、HTTP 要求、ヘッダー、プロキシ |
| iphlpapi.h、iptypes.h | iphlpapi | 6 | アダプター列挙、インターフェイス情報 |
| winsvc.h | advapi32 | 30 | サービス情報、制御、ハンドラー |
| setupapi.h | setupapi | 19 | デバイス列挙、インターフェイス、プロパティ |
| commctrl.h | comctl32 | 2 | TaskDialog、TaskDialogIndirect |

各ヘッダーから必要なインポートライブラリを要求します。サービスと SetupAPI は ANSI・Unicode の両方を用意しました。WinHTTP とタスクダイアログの文字列はワイド文字です。タスクダイアログを使用する実行ファイルには Common Controls v6 を有効化するマニフェストが必要です。TGE はマニフェストを自動挿入しません。

## 検証手順

- `make verify` では TGE の型とオフセット、宣言、インポート先、DLL エクスポート、実際の呼び出しを検査します。tests/windows_api.c を ANSI・Unicode それぞれ -O0 と -O2 で実行します。URL の解析、セッションの開閉、アダプター情報に必要なサイズの問い合わせ、空のデバイス情報リストの作成と解放、サービスマネージャーへの接続を行います。HTTP 要求の送信、サービス変更、画面表示は行いません。アダプターなしとサービスマネージャーへのアクセス拒否は許容します。TaskDialog は型とインポートの検査のみです。
- 追加で `python tests/windows_abi.py` を実行すると、MSYS2 UCRT64 の GCC で外部の MinGW-w64 ヘッダーを検査できます。Clang は `python tests/windows_abi.py --cc clang` で指定します。TGE の include ディレクトリを外部コンパイラの検索パスに設定しないでください。
- `make winabi` は GCC での参照値の比較と TGE の呼び出し検査を単独で行います。既に make verify を済ませた場合は上記の Python コマンドだけで追加検査できます。

## 検査の範囲と採取条件

tests/windows_abi.py は外部ヘッダーから Win64 COFF の専用セクションに定数を書き出し、tests/windows_api_layout.h の固定値と照合します。45型のサイズ・アラインメントと選択したフィールドの位置、および15定数の計339項目です。tests/windows_api_signatures.h は追加76関数のポインタ型を _Generic で検査します。両処理系で同じ宣言上の型名を使うため、ハンドルの型安全性や列挙型の区別まで保証する検査ではありません。

参照値は Zig 0.14.1 同梱の Clang 19.1.7 と MinGW-w64 ヘッダーで採取しました。Linux x86-64 では `python3 tests/windows_abi.py --zig /path/to/zig` で再検査できます。TGE 内部の Win64 コード生成とリンカーで ANSI・Unicode のインポート表を照合し、既存の tests/verify_abi.c で GCC の ms_abi と TGE の間の構造体・コールバックの受け渡しを確認しました。Windows 上の実行は別途必要です。

## 参照先

- [WinHttpOpen](https://learn.microsoft.com/windows/win32/api/winhttp/nf-winhttp-winhttpopen)
- [GetAdaptersAddresses](https://learn.microsoft.com/windows/win32/api/iphlpapi/nf-iphlpapi-getadaptersaddresses)
- [OpenSCManagerW](https://learn.microsoft.com/windows/win32/api/winsvc/nf-winsvc-openscmanagerw)
- [SetupDiGetClassDevsW](https://learn.microsoft.com/windows/win32/api/setupapi/nf-setupapi-setupdigetclassdevsw)
- [TaskDialogIndirect](https://learn.microsoft.com/windows/win32/api/commctrl/nf-commctrl-taskdialogindirect)
