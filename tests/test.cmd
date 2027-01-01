@echo off
setlocal
cd /d "%~dp0.."
if not exist build mkdir build
tge.exe cc -I tests\include tests\fixtures\embed_search.c -o build\embed_search.exe || exit /b 1
call :expect42 build\embed_search.exe || exit /b 1
tge.exe cc tests\enum_producer.c tests\enum_consumer.c -o build\enum_link.exe || exit /b 1
call :expect42 build\enum_link.exe || exit /b 1
tge.exe cc tests\enum_producer.c tests\enum_mismatch.c -o build\invalid_link.exe
if not "%errorlevel%"=="1" exit /b 1
echo Testing Windows API
tge.exe cc -mwindows tests\gui_entry.c -o build\gui_entry.exe || exit /b 1
tge.exe cc -rc tests\common_controls.rc tests\native_entry.c -o build\native_entry.exe || exit /b 1
build\native_entry.exe
set "nativeRC=%errorlevel%"
echo native_entry exit=%nativeRC% expected=42
if not "%nativeRC%"=="42" exit /b 1
echo Testing UCRT
tge.exe cc -o build\native_ucrt.exe tests\native_ucrt.c || exit /b 1
build\native_ucrt.exe ucrt
if not "%errorlevel%"=="42" exit /b 1
echo Testing example
tge.exe cc -o build\example.exe examples\example.c examples\fact.c -rc examples\example.rc || exit /b 1
call :expect42 build\example.exe A || exit /b 1
tge.exe strip build\example.exe build\example-strip.exe || exit /b 1
tge.exe cc -s -o build\example-s.exe examples\example.c examples\fact.c -rc examples\example.rc || exit /b 1
fc /b build\example-s.exe build\example-strip.exe >nul || exit /b 1
call :expect42 build\example-strip.exe A || exit /b 1
echo Testing loop
tge.exe cc -o build\loop.exe tests\fixtures\loop.c || exit /b 1
build\loop.exe A
if not "%errorlevel%"=="55" exit /b 1
tge.exe strip build\loop.exe build\loop-strip.exe || exit /b 1
tge.exe cc -s -o build\loop-s.exe tests\fixtures\loop.c || exit /b 1
fc /b build\loop-s.exe build\loop-strip.exe >nul || exit /b 1
build\loop-strip.exe A
if not "%errorlevel%"=="55" exit /b 1
echo Testing arithmetic
tge.exe cc -o build\arithmetic.exe tests\fixtures\arithmetic.c || exit /b 1
call :expect42 build\arithmetic.exe A || exit /b 1
tge.exe strip build\arithmetic.exe build\arithmetic-strip.exe || exit /b 1
tge.exe cc -s -o build\arithmetic-s.exe tests\fixtures\arithmetic.c || exit /b 1
fc /b build\arithmetic-s.exe build\arithmetic-strip.exe >nul || exit /b 1
call :expect42 build\arithmetic-strip.exe A || exit /b 1
echo Testing features
tge.exe cc -o build\features.exe tests\fixtures\features.c || exit /b 1
call :expect42 build\features.exe A || exit /b 1
tge.exe strip build\features.exe build\features-strip.exe || exit /b 1
tge.exe cc -s -o build\features-s.exe tests\fixtures\features.c || exit /b 1
fc /b build\features-s.exe build\features-strip.exe >nul || exit /b 1
call :expect42 build\features-strip.exe A || exit /b 1
echo Testing headers
tge.exe cc -o build\headers.exe tests\fixtures\headers.c || exit /b 1
call :expect42 build\headers.exe A || exit /b 1
tge.exe strip build\headers.exe build\headers-strip.exe || exit /b 1
tge.exe cc -s -o build\headers-s.exe tests\fixtures\headers.c || exit /b 1
fc /b build\headers-s.exe build\headers-strip.exe >nul || exit /b 1
call :expect42 build\headers-strip.exe A || exit /b 1
echo Testing modern
tge.exe cc -o build\modern.exe tests\fixtures\modern.c || exit /b 1
call :expect42 build\modern.exe A || exit /b 1
tge.exe strip build\modern.exe build\modern-strip.exe || exit /b 1
tge.exe cc -s -o build\modern-s.exe tests\fixtures\modern.c || exit /b 1
fc /b build\modern-s.exe build\modern-strip.exe >nul || exit /b 1
call :expect42 build\modern-strip.exe A || exit /b 1
echo Testing callback
tge.exe cc -o build\callback.exe tests\fixtures\callback.c || exit /b 1
call :expect42 build\callback.exe A || exit /b 1
tge.exe strip build\callback.exe build\callback-strip.exe || exit /b 1
tge.exe cc -s -o build\callback-s.exe tests\fixtures\callback.c || exit /b 1
fc /b build\callback-s.exe build\callback-strip.exe >nul || exit /b 1
call :expect42 build\callback-strip.exe A || exit /b 1
echo Testing args
tge.exe cc -o build\args.exe tests\fixtures\args.c tests\fixtures\data.c || exit /b 1
call :expect42 build\args.exe A || exit /b 1
tge.exe strip build\args.exe build\args-strip.exe || exit /b 1
tge.exe cc -s -o build\args-s.exe tests\fixtures\args.c tests\fixtures\data.c || exit /b 1
fc /b build\args-s.exe build\args-strip.exe >nul || exit /b 1
call :expect42 build\args-strip.exe A || exit /b 1
echo Testing aggregate
tge.exe cc -o build\aggregate.exe tests\fixtures\aggregate.c || exit /b 1
call :expect42 build\aggregate.exe A || exit /b 1
tge.exe strip build\aggregate.exe build\aggregate-strip.exe || exit /b 1
tge.exe cc -s -o build\aggregate-s.exe tests\fixtures\aggregate.c || exit /b 1
fc /b build\aggregate-s.exe build\aggregate-strip.exe >nul || exit /b 1
call :expect42 build\aggregate-strip.exe A || exit /b 1
echo Testing embed
tge.exe cc -o build\embed.exe tests\fixtures\embed.c || exit /b 1
call :expect42 build\embed.exe A || exit /b 1
tge.exe strip build\embed.exe build\embed-strip.exe || exit /b 1
tge.exe cc -s -o build\embed-s.exe tests\fixtures\embed.c || exit /b 1
fc /b build\embed-s.exe build\embed-strip.exe >nul || exit /b 1
call :expect42 build\embed-strip.exe A || exit /b 1
echo Testing pointers
tge.exe cc -o build\pointers.exe tests\fixtures\pointers.c || exit /b 1
call :expect42 build\pointers.exe A || exit /b 1
tge.exe strip build\pointers.exe build\pointers-strip.exe || exit /b 1
tge.exe cc -s -o build\pointers-s.exe tests\fixtures\pointers.c || exit /b 1
fc /b build\pointers-s.exe build\pointers-strip.exe >nul || exit /b 1
call :expect42 build\pointers-strip.exe A || exit /b 1
echo Testing bitops
tge.exe cc -o build\bitops.exe tests\fixtures\bitops.c || exit /b 1
call :expect42 build\bitops.exe A || exit /b 1
tge.exe strip build\bitops.exe build\bitops-strip.exe || exit /b 1
tge.exe cc -s -o build\bitops-s.exe tests\fixtures\bitops.c || exit /b 1
fc /b build\bitops-s.exe build\bitops-strip.exe >nul || exit /b 1
call :expect42 build\bitops-strip.exe A || exit /b 1
echo Testing bitfields
tge.exe cc -o build\bitfields.exe tests\fixtures\bitfields.c || exit /b 1
call :expect42 build\bitfields.exe A || exit /b 1
tge.exe strip build\bitfields.exe build\bitfields-strip.exe || exit /b 1
tge.exe cc -s -o build\bitfields-s.exe tests\fixtures\bitfields.c || exit /b 1
fc /b build\bitfields-s.exe build\bitfields-strip.exe >nul || exit /b 1
call :expect42 build\bitfields-strip.exe A || exit /b 1
echo Testing field_layout
tge.exe cc -o build\field_layout.exe tests\fixtures\field_layout.c || exit /b 1
call :expect42 build\field_layout.exe A || exit /b 1
tge.exe strip build\field_layout.exe build\field_layout-strip.exe || exit /b 1
tge.exe cc -s -o build\field_layout-s.exe tests\fixtures\field_layout.c || exit /b 1
fc /b build\field_layout-s.exe build\field_layout-strip.exe >nul || exit /b 1
call :expect42 build\field_layout-strip.exe A || exit /b 1
echo Testing record_test
tge.exe cc -o build\record_test.exe tests\fixtures\record_test.c tests\fixtures\records.c || exit /b 1
call :expect42 build\record_test.exe A || exit /b 1
tge.exe strip build\record_test.exe build\record_test-strip.exe || exit /b 1
tge.exe cc -s -o build\record_test-s.exe tests\fixtures\record_test.c tests\fixtures\records.c || exit /b 1
fc /b build\record_test-s.exe build\record_test-strip.exe >nul || exit /b 1
call :expect42 build\record_test-strip.exe A || exit /b 1
echo Testing record_edges
tge.exe cc -o build\record_edges.exe tests\fixtures\record_edges.c || exit /b 1
call :expect42 build\record_edges.exe A || exit /b 1
tge.exe strip build\record_edges.exe build\record_edges-strip.exe || exit /b 1
tge.exe cc -s -o build\record_edges-s.exe tests\fixtures\record_edges.c || exit /b 1
fc /b build\record_edges-s.exe build\record_edges-strip.exe >nul || exit /b 1
call :expect42 build\record_edges-strip.exe A || exit /b 1
echo Testing types_test
tge.exe cc -o build\types_test.exe tests\fixtures\types_test.c || exit /b 1
call :expect42 build\types_test.exe A || exit /b 1
tge.exe strip build\types_test.exe build\types_test-strip.exe || exit /b 1
tge.exe cc -s -o build\types_test-s.exe tests\fixtures\types_test.c || exit /b 1
fc /b build\types_test-s.exe build\types_test-strip.exe >nul || exit /b 1
call :expect42 build\types_test-strip.exe A || exit /b 1
echo Testing vm
tge.exe cc -o build\vm.exe tests\fixtures\vm.c || exit /b 1
call :expect42 build\vm.exe A || exit /b 1
tge.exe strip build\vm.exe build\vm-strip.exe || exit /b 1
tge.exe cc -s -o build\vm-s.exe tests\fixtures\vm.c || exit /b 1
fc /b build\vm-s.exe build\vm-strip.exe >nul || exit /b 1
call :expect42 build\vm-strip.exe A || exit /b 1
echo Testing floating
tge.exe cc -o build\floating.exe tests\fixtures\floating.c || exit /b 1
call :expect42 build\floating.exe A || exit /b 1
tge.exe strip build\floating.exe build\floating-strip.exe || exit /b 1
tge.exe cc -s -o build\floating-s.exe tests\fixtures\floating.c || exit /b 1
fc /b build\floating-s.exe build\floating-strip.exe >nul || exit /b 1
call :expect42 build\floating-strip.exe A || exit /b 1
echo Testing preprocess
tge.exe cc -o build\preprocess.exe tests\fixtures\preprocess.c || exit /b 1
call :expect42 build\preprocess.exe A || exit /b 1
tge.exe strip build\preprocess.exe build\preprocess-strip.exe || exit /b 1
tge.exe cc -s -o build\preprocess-s.exe tests\fixtures\preprocess.c || exit /b 1
fc /b build\preprocess-s.exe build\preprocess-strip.exe >nul || exit /b 1
call :expect42 build\preprocess-strip.exe A || exit /b 1
echo Testing initialization
tge.exe cc -o build\initialization.exe tests\fixtures\initialization.c tests\fixtures\linkage.c || exit /b 1
call :expect42 build\initialization.exe A || exit /b 1
tge.exe strip build\initialization.exe build\initialization-strip.exe || exit /b 1
tge.exe cc -s -o build\initialization-s.exe tests\fixtures\initialization.c tests\fixtures\linkage.c || exit /b 1
fc /b build\initialization-s.exe build\initialization-strip.exe >nul || exit /b 1
call :expect42 build\initialization-strip.exe A || exit /b 1
echo Testing nested
tge.exe cc -o build\nested.exe tests\fixtures\nested.c || exit /b 1
call :expect42 build\nested.exe A || exit /b 1
tge.exe strip build\nested.exe build\nested-strip.exe || exit /b 1
tge.exe cc -s -o build\nested-s.exe tests\fixtures\nested.c || exit /b 1
fc /b build\nested-s.exe build\nested-strip.exe >nul || exit /b 1
call :expect42 build\nested-strip.exe A || exit /b 1
echo Testing external
tge.exe cc -o build\external.exe tests\fixtures\external.c tests\fixtures\values.c || exit /b 1
call :expect42 build\external.exe A || exit /b 1
tge.exe strip build\external.exe build\external-strip.exe || exit /b 1
tge.exe cc -s -o build\external-s.exe tests\fixtures\external.c tests\fixtures\values.c || exit /b 1
fc /b build\external-s.exe build\external-strip.exe >nul || exit /b 1
call :expect42 build\external-strip.exe A || exit /b 1
echo Testing future
tge.exe cc -o build\future.exe tests\fixtures\future.c || exit /b 1
call :expect42 build\future.exe || exit /b 1
echo Testing include_search
tge.exe cc -I tests\include -o build\include_search.exe tests\fixtures\include_search.c || exit /b 1
call :expect42 build\include_search.exe || exit /b 1
for %%F in (all_headers file_io windows_basics ansi_api sdk_headers) do (
  echo Testing %%F
  call :compile_case %%F || exit /b 1
  call :expect42 build\%%F.exe || exit /b 1
)
for %%F in (qualifiers_test composite bounds_test scope_test unicode_test rescan wide inline_test hidden library_test macro_expansion comma_operator static_objects literal_prefix decl syntax void_expressions windows_entry ucrt_library header_coverage attrs unicode orders infer flow constants enums packed hide nested_override tls_aligned atomic_test atomic_types priority shadow override unwind_test paste_test) do (
  echo Testing %%F
  tge.exe cc -o build\%%F.exe tests\fixtures\%%F.c || exit /b 1
  call :expect42 build\%%F.exe || exit /b 1
)
echo Testing union
tge.exe cc -o build\union.exe tests\fixtures\union_a.c tests\fixtures\union_b.c || exit /b 1
call :expect42 build\union.exe || exit /b 1
echo Testing tls
tge.exe cc -o build\tls.exe tests\fixtures\tls_test.c tests\fixtures\tls_other.c || exit /b 1
call :expect42 build\tls.exe || exit /b 1
echo The next 147 diagnostics are expected.
tge.exe cc -o build\late.exe tests\late_a.c tests\late_b.c
if errorlevel 2 exit /b 1
if not errorlevel 1 exit /b 1
tge.exe cc -o build\conflict.exe tests\unit_a.c tests\unit_b.c tests\unit_c.c
if errorlevel 2 exit /b 1
if not errorlevel 1 exit /b 1
for %%F in (unit_d unit_e) do (
  tge.exe cc -o build\conflict.exe tests\unit_a.c tests\%%F.c
  if errorlevel 2 exit /b 1
  if not errorlevel 1 exit /b 1
)
tge.exe cc -o build\mismatch.exe tests\fixtures\records.c tests\mismatch.c
if errorlevel 2 exit /b 1
if not errorlevel 1 exit /b 1
for %%F in (tests\invalid\*.c) do (
  tge.exe cc -o build\invalid.exe "%%F"
  if errorlevel 2 exit /b 1
  if not errorlevel 1 exit /b 1
)
echo OK
exit /b 0

:expect42
%*
set "test_status=%errorlevel%"
if "%test_status%"=="42" exit /b 0
echo FAILED %1 exit=%test_status% expected=42
exit /b 1

:compile_case
tge.exe cc -o build\%1.exe tests\%1.c
set "compile_status=%errorlevel%"
if "%compile_status%"=="0" exit /b 0
echo FAILED compiling tests\%1.c exit=%compile_status%
exit /b 1
