@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64

cd /d "H:\Projects\Unicode to bijoy"

echo [1/3] Compiling resource...
rc /fo build\app.res src\app.rc
if errorlevel 1 goto :fail

echo [2/3] Compiling source...
cl /nologo /std:c++17 /EHsc /utf-8 /DUNICODE /D_UNICODE /W3 /O2 ^
    /Fo:build\ ^
    src\main.cpp src\converter.cpp src\mapping_tables.cpp ^
    build\app.res ^
    /Fe:build\UnicodeToBijoy.exe ^
    /link user32.lib gdi32.lib comctl32.lib comdlg32.lib
if errorlevel 1 goto :fail

echo [3/3] Build SUCCESS!
echo Output: build\UnicodeToBijoy.exe
goto :end

:fail
echo BUILD FAILED!

:end
