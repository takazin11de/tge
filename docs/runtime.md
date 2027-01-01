# ランタイムと標準ライブラリ

[概要](../README.md) · [資料一覧](README.md)

コマンドはリポジトリのルートで実行します。

## 静的ランタイム libtgecrt.a

通常のビルドでは、最初に Clang で `tge.exe` を作り、その TGE 自身で `runtime/` 内の C ソースをコンパイルし、`tge archive` で `lib/libtgecrt.a` を生成します。ソース ZIP にこの生成物は含まれません。`mingw32-make runtime` でも生成できます。配布時は生成済みのアーカイブを含む `lib/` をコピーしてください。

対象のヘッダーを読み込むとライブラリが自動指定されます。分割コンパイルでも IR と COFF に指定が引き継がれるため、以下の例では追加のリンクオプションは不要です。

```sh
./tge.exe cc -fhosted -c tests/generic_library.c -o generic_library.o
./tge.exe link generic_library.o -o generic_library.exe
```

明示的な指定は `-ltgecrt` です。リンカーは参照された関数を含むオブジェクト単位で取り込みます。ヘッダーを使わずランタイムも参照しない単独のプログラムには自動指定されません。既存のオブジェクトと IR は、ヘッダーを更新した後に再生成してください。

`python tests/runtime.py` で今回の検査だけを実行できます。失敗時には実行モードと終了コードを表示し、対応する検査があればソース行も表示します。

## C23 標準ライブラリ（Windows x64）

```sh
./tge.exe cc -fhosted -O2 tests/generic_library.c -o generic_library.exe
./generic_library.exe
```

このテストの正常終了コードは 42 です。`mingw32-make verify` では既定のフリースタンディング環境とホスト環境の両方で実行します。ホスト環境では一時ファイルへの書き込みと読み戻しも確認します。UTF-8 ロケールを利用できる Windows 11 の UCRT を想定しています。

| ヘッダー | 提供内容 |
|---|---|
| `stdlib.h`、`inttypes.h`、`wchar.h` | `strtol`、`strtoul`、`strtoll`、`strtoull`、`strtoimax`、`strtoumax` と対応するワイド文字版で基数 0・2 の 0b／0B 接頭辞に対応 |
| `stdlib.h`、`wchar.h` | `bsearch`、`wcschr`、`wcsrchr`、`wcspbrk`、`wcsstr`、`wmemchr` の戻り値に検索対象の const を反映 |
| `time.h` | `gmtime_r`、`localtime_r`、`timespec_getres`。TIME_UTC の分解能は FILETIME の表現単位 100 ns とし、実際の時計精度は保証しません |
| `uchar.h` | 現在のロケールのマルチバイト列と UTF-8 コード単位を相互変換する `mbrtoc8`、`c8rtomb` |
| `math.h`、`tgmath.h` | `roundeven`、`fmaximum`・`fminimum` 各系列、`exp10`、`exp10m1`、`exp2m1`、`logp1`、`log2p1`、`log10p1`、`rsqrt`、`nextup`、`nextdown` |

`-ffreestanding` でも UCRT を使用する関数を呼ぶと UCRT が必要です。ヘッダーとインポートライブラリは同じ版を使ってください。UTF-8 変換では変換方向ごとにゼロ初期化した別々の `mbstate_t` を渡すことを推奨します。状態ポインターを省略すると、同じ変換関数の内部状態が翻訳単位をまたいで共有されます。

C23 の対応は部分的です。数学関数の一部は UCRT 関数の組み合わせで、すべての入力での正しい丸めや浮動小数点例外の完全な再現は保証しません。

## 汎用アトミック型

構造体・共用体・複素数の `_Atomic(T)` に対して、オブジェクト全体の読み書き、初期化、交換、比較交換を行えます。配列は要素をアトミック型にします。個々のメンバーを直接操作せず、読み出したコピーを変更して比較交換してください。使用例は [並行更新テスト](../tests/generic_atomic_threads.c) にあります。

Win64 では 1・2・4・8 バイトの型に既存の命令を使用します。その他のサイズでは `atomic_is_lock_free` が偽となり、`libtgecrt.a` 内のスピンロックを使用します。フリースタンディングでもこのライブラリが必要です。オブジェクトの配置を変更したため、既存のオブジェクトファイルも再生成してください。

## 標準ライブラリの型と変換

`math.h` の long double 版は関数ポインタを取得しても宣言どおりの型になります。
Win64 では double と long double の仮数部・指数部の幅は同じです。
`tgmath.h` は長倍精度の引数を考慮して関数を選択します。
`strtold` と `wcstold` も long double を返します。
`FLT_ROUNDS` は実行時に MXCSR を読み取るため、静的アサート用の整数定数式には使えません。

```c
#include <stdlib.h>
#include <tgmath.h>
static_assert(_Generic(sin(1.0L), long double: 1, default: 0));
int main(void) {
    char text[16];
    int n = strfroml(text, sizeof text, "%.2f", 1.25L);
    return n == 4 ? 42 : 1;
}
```

`strfromf`、`strfromd`、`strfroml` は単一の浮動小数点書式を受け取り、終端を含まない必要文字数を返します。
切り詰め時も必要文字数を返し、長さ 0 の場合は NULL を指定できます。
`assert` は失敗時にファイル、行、関数、式を標準エラーに出力して abort を呼びます。
`NDEBUG` を変更した後は assert.h を再度インクルードしてください。

`localeconv` は UCRT から得られる項目をスレッドごとの struct lconv に転記します。
国際通貨表記用の独立した配置情報を UCRT から取得できないため、
追加の 6 項目には情報が利用できないことを示す CHAR_MAX を設定します。
文字列は UCRT 所有です。ロケール変更後は再取得してください。

## setjmp.h と非局所ジャンプ

Windows x64 の `-ffreestanding` と `-fhosted` の両方で使えます。
非局所ジャンプの実装は SEH、外部 CRT、OS API を呼び出しません。
ホスト環境の起動処理や他の標準ライブラリ関数の依存関係は従来どおりです。

```c
#include <setjmp.h>

static jmp_buf env;
static void stop(void) { longjmp(env, 42); }

int main(void) {
    switch (setjmp(env)) {
    case 0: stop();
    case 42: return 42;
    default: return 1;
    }
}
```

- 初回の戻り値は 0 です。`longjmp(env, 0)` から復帰すると 1 になります。
- `setjmp` は if や switch の制御式全体、整数定数式との比較など、規格で許された位置で使用してください。代入や初期化の式での使用は避けてください。
- 同じスレッドで、保存した関数の呼び出しがまだ継続している場合だけ復帰できます。バッファの書き換えや他社 CRT との混用はできません。
- 保存後に変更され、復帰後も値が必要な保存元関数の自動変数には volatile を付けてください。
- 丸め方向と浮動小数点例外フラグは longjmp 時点の状態を維持します。
- SEH の巻き戻し、__finally、C++ のデストラクタ、ロック解放などは行いません。これらの処理が必要なフレームを飛び越えないでください。

## 複素数と虚数

```c
#include <complex.h>
int main(void) {
    double complex z = 3.0 + 4.0 * I;
    return csqrt(z) == CMPLX(2.0, 1.0) && cabs(z) == 5.0 ? 42 : 1;
}
```

`float _Complex`、`double _Complex`、`long double _Complex` に対応しています。
`<complex.h>` は `I`、`CMPLXF`、`CMPLX`、`CMPLXL` と、実部・虚部、絶対値、偏角、共役、射影、指数・対数、べき乗、平方根、三角・双曲線関数およびその逆関数を提供します。
`<tgmath.h>` の `sqrt(z)`、`fabs(z)` なども複素数型に応じて関数を選択します。

Win64 では long double も binary64 です。超越関数は binary64 の計算を共用します。

`float _Imaginary`、`double _Imaginary`、`long double _Imaginary` は虚部の係数だけを格納します。
`<complex.h>` の `I` と `_Imaginary_I` は float imaginary 型です。従来の float complex 型の単位には `_Complex_I` を使用してください。

```c
#include <complex.h>
double imaginary y = 3.0 * I;
double complex z = 2.0 + 3.0 * I;
```

虚数から実数への変換では正のゼロになり、bool への変換では虚部が非ゼロかを判定します。
虚数リテラル拡張は未対応です。

複素数学関数では C23 Annex G を参照し、符号付きゼロ、無限大、NaN、分岐線上の値と例外フラグを処理します。
例外を観測するコードには `#pragma STDC FENV_ACCESS ON` を指定してください。

有限の入力に対して次の計算を整数演算で行い、指定された丸め方向で出力精度に直接丸めます。

- `cabs` の絶対値
- `csqrt` の実部と虚部
- `cpow(z, 2)` の実部と虚部、`cpow(z, 0.5)` の平方根

上記には f 版と l 版も含まれます。計算量は従来の近似式より増えます。
`clog` は単位円付近で二乗和から 1 を引いてから丸めます。
一般の複素指数と超越関数について、すべての入力、丸めモードでの正しい丸めや例外フラグの完全な一致は未検証です。
特に cpow、極端な有限値、binary64 から float への変換、NaN のペイロードには制限があります。
`__STDC_IEC_60559_COMPLEX__` は定義していません。

## C23 の数学関数

`<math.h>` で個別の関数、`<tgmath.h>` で型に応じて関数を選ぶマクロを使用できます。実装は libtgecrt.a に含まれます。

```c
#include <tgmath.h>
#include <stdio.h>

int main(void) {
    printf("%.1f %.1f %.1f\n", sinpi(0.5), rootn(-27.0, 3),
           fromfp(2.5, FP_INT_TONEAREST, 8));
    return 0;
}
```

この例は `1.0 -3.0 2.0` を表示します。sinpi の引数は π の倍数です。

| 分類 | 関数・マクロ |
|---|---|
| π 単位の三角関数 | sinpi、cospi、tanpi、asinpi、acospi、atanpi、atan2pi |
| べき乗・指数 | pown、powr、rootn、compoundn、llogb |
| 丸め方向と幅を指定する変換 | fromfp、ufromfp、fromfpx、ufromfpx、FP_INT_* |
| 分類・比較 | iscanonical、issignaling、iseqsig、canonicalize、totalorder、totalordermag |
| NaN のペイロード | getpayload、setpayload、setpayloadsig |
| 縮小演算 | fadd、fsub、fmul、fdiv、ffma、fsqrt と対応する long double 入力版 |
| 隣接値 | nexttowardf と nexttoward 系列の関数宣言 |

`pown`、`rootn`、`compoundn` の第2引数は long long です。`fromfp` 系列は丸めた整数値を浮動小数点型で返します。幅がゼロの場合や範囲外のときは NaN を返し、errno を EDOM にします。型総称マクロは pow、atan2、hypot、fma、frexp、ldexp などにも追加しました。

現行の Windows x64 では float が binary32、double と long double が binary64 です。10進浮動小数点型は実装対象外です。

`python tests/math_functions.py` で数学関数の回帰テストを実行できます。

## 浮動小数点環境と縮小演算

```c
#include <fenv.h>
#include <math.h>
#pragma STDC FENV_ACCESS ON

int main(void) {
    fenv_t saved;
    feholdexcept(&saved);
    (void)(1.0 / 0.0);
    int raised = fetestexcept(FE_DIVBYZERO);
    fesetenv(&saved);
    return raised ? 0 : 1;
}
```

- 実行中の丸めモードや例外フラグを観測するコードには `#pragma STDC FENV_ACCESS ON` をファイルスコープまたはブロックの先頭に指定します。OFF と DEFAULT も使用できます。翻訳単位全体に適用する場合は `tge cc -frounding-math` または `tge cfront -frounding-math` を使用します。既定は OFF です。
- ON では通常の実行時浮動小数点演算・比較・型変換をその場で実行し、結果が未使用でも例外フラグを観測できるようにします。静的初期化や定数式は翻訳時の評価を維持します。
- FE_INVALID、FE_DIVBYZERO、FE_OVERFLOW、FE_UNDERFLOW、FE_INEXACT と、最近接偶数・下向き・上向き・ゼロ方向の丸めに対応します。環境全体は fegetenv と fesetenv、制御モードだけなら fegetmode と fesetmode で保存・復元できます。thrd_create は親の環境を子に引き継ぎます。
- fadd、fsub、fmul、fdiv、ffma、fsqrt と対応する long double 入力版は、整数で正確な結果と丸め境界を比較して戻り値を決めます。中間の binary64 への丸めを行いません。速度より精度を優先した実装です。通常の `(float)(x+y)` の意味は変わりません。
- Windows x64 の SSE/SSE2 と MXCSR を対象にしています。既定の例外マスクを前提とし、feraiseexcept は状態フラグを設定します。SEH トラップ、x87 状態、外部で設定された DAZ・FTZ モードの完全な再現は対象外です。縮小演算は丸め後の微小性を判定します。UCRT に委ねる超越関数を含む附属書 F 全体の適合性は保証せず、__STDC_IEC_60559_BFP__ は定義しません。
- 旧版とは fenv_t の内容が異なるため、ヘッダーとランタイムを同時に更新し、オブジェクトと IR を再生成してください。`python tests/floating_environment.py` で今回の追加テストを実行できます。

## スレッド（Windows x64）

```sh
./tge.exe cc -fhosted examples/threads.c -o threads.exe
./threads.exe
```

この例は子スレッドで計算した 42 を表示します。`<threads.h>` を読み込むと `libtgecrt.a` を自動でリンクします。UCRT と Kernel32 を利用し、追加のスレッド用 DLL や `-pthread` は不要です。Windows x64 では `__STDC_NO_THREADS__` は定義しません。

| 機能 | API |
|---|---|
| 生成と終了 | thrd_create、thrd_current、thrd_equal、thrd_join、thrd_detach、thrd_exit |
| 待機 | thrd_sleep、thrd_yield |
| ミューテックス | mtx_init、mtx_lock、mtx_trylock、mtx_timedlock、mtx_unlock、mtx_destroy |
| 条件変数 | cnd_init、cnd_signal、cnd_broadcast、cnd_wait、cnd_timedwait、cnd_destroy |
| 一度だけの初期化 | once_flag、ONCE_FLAG_INIT、call_once |
| スレッド固有データ | tss_create、tss_set、tss_get、tss_delete、TSS_DTOR_ITERATIONS |

- 生成に成功したスレッドには `thrd_join` または `thrd_detach` を1回行ってください。引数の参照先はスレッドが使い終えるまで有効に保ちます。
- 条件変数はミューテックスを1回ロックした状態で、待機条件を while で再確認してください。タイムアウトでもロックを再取得します。
- `mtx_timedlock` と `cnd_timedwait` は TIME_UTC の絶対時刻、`thrd_sleep` は相対時間を受け取ります。Windows の待機時間はミリ秒単位に切り上げます。シグナルによるスリープの中断は実装していません。
- TSS のデストラクタは開始関数の return と `thrd_exit` で最大4巡実行します。Win32 API による直接のスレッド終了やプロセス強制終了時は対象外です。
- `thread_local` と `_Thread_local` は直接リンク、`cc -c`、`cfront` → `genobj`、静的ライブラリで使用できます。別ファイルからの参照には `extern thread_local int counter;` のように宣言し、1ファイルで定義してください。

`python tests/threads.py` でスレッド関連のテストだけを実行できます。

## C23 の書式付き入出力

```c
#include <stdio.h>
#include <inttypes.h>

int main(void) {
    unsigned x = 0;
    if (sscanf("0b101010", "%b", &x) != 1) return 1;
    printf("%#08b %w32u %w64d\n", x, x, -42LL);
    printf("%#" PRIB64 "\n", (uint64_t)x);
    return 0;
}
```

出力は1行目が `0b101010 42 -42`、2行目が `0B101010` です。

- 出力は `%b` と `%B`、入力は `%b` に対応します。入力の `%i` でも 0b と 0B を認識します。
- 整数の長さ修飾子 `wN` と `wfN` の N は 8、16、32、64 です。現行の TGE では int_fastN_t と intN_t の幅は同じです。
- `inttypes.h` に PRIb、PRIB、SCNb 各系列の幅別、LEAST、FAST、MAX、PTR マクロを追加しました。
- 通常文字版とワイド文字版の文字列・ファイル入出力、va_list を受け取る v 系列で利用できます。ヘッダー更新後はアプリケーションのオブジェクトも再生成してください。

`tge cc -Wformat -Werror main.c -o main.exe` で書式の警告をエラーとして扱えます。直接呼び出す printf・scanf 系列のリテラル書式について、変換指定、引数の型と個数、幅・精度の * 引数を検査します。動的な書式、関数ポインター経由の呼び出し、独自ラッパー、va_list の中身は検査しません。警告は `-Wall` に含まれ、`-Wno-format` で無効化できます。

`python tests/formatted_io.py` で書式のテストだけを実行できます。

## 128ビット整数

Win64 で `__int128` と `unsigned __int128` を使用できます。どちらもサイズとアラインメントは16バイトで、`__SIZEOF_INT128__` は16です。

```c
typedef unsigned __int128 u128;

u128 join_words(unsigned long long high, unsigned long long low) {
    return ((u128)high << 64) | low;
}
```

64ビットを超える値は上記のように演算前にキャストします。一部の演算には自動リンクされる libtgecrt.a が必要です。[実装範囲と制限](int128.md)を参照してください。
