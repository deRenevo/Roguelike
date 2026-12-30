@echo off
setlocal

if not exist "bin" mkdir "bin"

echo Building Bin\ClangTidyWrapper.exe...
g++ -std=c++26 -O3 -march=native -flto -DNDEBUG -static -static-libgcc -static-libstdc++ ClangTidyWrapper.cpp -o Bin\ClangTidyWrapper.exe

if %errorlevel% neq 0 (
    echo [ERROR] Build failed!
    pause
    exit /b %errorlevel%
)

echo [OK] Build succeeded: bin\ClangTidyWrapper.exe
endlocal
