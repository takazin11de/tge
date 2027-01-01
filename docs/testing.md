# 検証とセルフホスティング

[概要](../README.md) · [資料一覧](README.md)

コマンドはリポジトリのルートで実行します。

## Windows API と ABI

WinHTTP、IP Helper、サービス、SetupAPI、タスクダイアログの計76関数を追加しました。通常の検査は `make verify`、MinGW-w64 GCC を使用する ABI 比較は `make winabi` で実行できます。[対応範囲と検証方法](windows-abi.md)

## GCC・Clangとの比較

Windows x64 の MinGW-w64 環境で gcc と clang を PATH に追加し、`make compare` を実行します。追加のコンパイラが必要なため、通常の `make verify` と独立しています。[比較方法と再現手順](../tests/differential/README.md)

## C23 言語検査

`make verify` で通常のテストに続いて 296 件の言語検査を実行します。単独で実行するには `python tests/c23/audit.py` を使用してください。結果は `tests/c23/windows.csv` に出力します。判定方法は [検査の説明](../tests/c23/README.md) を参照してください。

## セルフホスティング（Windows x64）

MSYS2 UCRT64 で Clang、Python 3、mingw32-make を用意し、展開先のルートで実行してください。

```sh
mingw32-make selfhost-verify
```

1. 通常の Clang ビルドを第1世代として使います。既存の tge.exe が別のコンパイラで作られている場合は、先に mingw32-make clean を実行してください。
2. 第1世代でランタイムを再構築し、src/driver/self.c から第2世代を生成します。
3. 第2世代で同じ手順を繰り返し、第3世代を生成します。
4. 両世代の tge.exe と lib/libtgecrt.a の SHA-256 を表示し、全バイトを比較します。不一致なら最初の相違位置を表示して停止します。
5. 第3世代で tests/verify.cmd を実行します。比較だけなら mingw32-make selfhost を使用してください。

生成先は実行ごとに新規作成する build/selfhost-*/stage2 と stage3 です。ルートの第1世代は自己ビルドで上書きしません。各世代は同じディレクトリの include と lib と一緒に使用してください。Windows の UCRT は引き続き必要です。

比較の基準は Clang です。Linux 上の代替実行環境で GCC を起点にした試行では、第2世代と第3世代に差があり、第3世代と第4世代で一致しました。原因は未確定です。

