@echo off
setlocal
cd /d "%~dp0.."
set "TGE_RUNNER="
tge.exe --version || exit /b 1
call tests\test.cmd || exit /b 1
python tests\language_diagnostics.py || exit /b 1
python tests\command_tools.py || exit /b 1
python tests\dependencies.py || exit /b 1
python tests\external.py || exit /b 1
python tests\controls.py || exit /b 1
python tests\kernel_api.py || exit /b 1
python tests\gui_api.py || exit /b 1
python tests\windows_headers.py || exit /b 1
python tests\windows_api.py || exit /b 1
python tests\exports.py || exit /b 1
python tools\sdk\sdk26100.py --tge-only || exit /b 1
python tests\standalone_headers.py || exit /b 1
python tests\startup.py || exit /b 1
python tests\stress.py || exit /b 1
python tests\verify_ucrt.py tge.exe build\native_ucrt.exe build\ucrt_library.exe || exit /b 1
python tests\verify_windows_entry.py build\gui_entry.exe build\native_entry.exe || exit /b 1
python tests\modes.py || exit /b 1
tge.exe cc -fsyntax-only tests\type_layout.c || exit /b 1
tge.exe cc -o build\type_layout.exe tests\type_layout.c || exit /b 1
build\type_layout.exe
if not "%errorlevel%"=="42" exit /b 1
echo Win64 ABI and type layout OK
python tests\coff.py || exit /b 1
python tests\sections.py || exit /b 1
tge.exe cc -c tests\native_ucrt.c -o build\native_ucrt.obj || exit /b 1
tge.exe cc build\native_ucrt.obj -o build\split_ucrt.exe || exit /b 1
build\split_ucrt.exe ucrt
if not "%errorlevel%"=="42" exit /b 1
echo Separate UCRT execution OK
tge.exe link --version || exit /b 1
python tests\static_archive.py || exit /b 1
python tests\stages.py || exit /b 1
python tests\codegen\optimization.py || exit /b 1
python tests\codegen\register_coloring.py || exit /b 1
python tests\codegen\global_allocation.py || exit /b 1
python tests\codegen\spill.py || exit /b 1
python tests\codegen\direct_emission.py || exit /b 1
python tests\codegen\compact_code.py || exit /b 1
python tests\codegen\calling_convention.py || exit /b 1
python tests\codegen\value_width.py || exit /b 1
python tests\codegen\frame.py || exit /b 1
python tests\editor\editor_protocol.py || exit /b 1
python tests\editor\editor_navigation.py || exit /b 1
python tests\editor\editor_layout.py || exit /b 1
python tests\codegen\promote_memory.py || exit /b 1
python tests\codegen\gvn.py || exit /b 1
python tests\search_paths.py || exit /b 1
python tests\dll_exports.py || exit /b 1
python tests\dll_imports.py || exit /b 1
python tests\codegen\ssa.py || exit /b 1
python tests\codegen\encoding.py || exit /b 1
python tests\runtime.py || exit /b 1
python tests\formatted_io.py || exit /b 1
python tests\threads.py || exit /b 1
python tests\math_functions.py || exit /b 1
python tests\floating_environment.py || exit /b 1
python tests\complex_math.py || exit /b 1
python tests\imaginary.py || exit /b 1
python tests\nonlocal_jump.py || exit /b 1
python tests\standard_library.py || exit /b 1
python tests\generic_atomic.py || exit /b 1
python tests\int128.py || exit /b 1
python tests\c23\audit.py || exit /b 1
echo TGE 0.50 verification complete
exit /b 0
