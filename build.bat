@echo off
REM Compila o interpretador MiniPort (requer gcc / MinGW no PATH)
gcc -std=c99 -Wall -Wextra -O2 -o miniport.exe src\main.c src\preproc.c src\lexer.c src\ast.c src\parser.c src\semantic.c src\interp.c
if errorlevel 1 (
    echo Falha na compilacao.
    exit /b 1
)
echo Compilado: miniport.exe
