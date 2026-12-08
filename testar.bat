@echo off
REM ==========================================================================
REM  Roda todos os exemplos e confere se cada um termina na fase esperada.
REM  A fase esperada vem do nome do arquivo:
REM    validos\*        -> 0 (executa com sucesso)
REM    preproc_*, lexico_* -> 2   sintatico_* -> 3
REM    semantico_*      -> 4      execucao_*  -> 5
REM  Se existir um arquivo .in com o mesmo nome, ele e usado como entrada (leia).
REM  Uso:  testar.bat        (resumo)
REM        testar.bat -v     (mostra tambem a saida de cada programa)
REM ==========================================================================
setlocal enabledelayedexpansion
chcp 65001 >nul
if not exist miniport.exe call .\build.bat
set VERBOSO=%1
set PASSOU=0
set FALHOU=0

for %%F in (exemplos\validos\*.mp exemplos\invalidos\*.mp) do call :teste "%%F"

echo.
echo ==========================================================
echo  Resultado: !PASSOU! teste(s) OK, !FALHOU! falha(s)
echo ==========================================================
exit /b !FALHOU!

:teste
set "ARQ=%~1"
set "NOME=%~n1"
set "ENTRADA=%~dpn1.in"
set ESPERADO=0
if "!NOME:~0,8!"=="preproc_"   set ESPERADO=2
if "!NOME:~0,7!"=="lexico_"    set ESPERADO=2
if "!NOME:~0,10!"=="sintatico_" set ESPERADO=3
if "!NOME:~0,10!"=="semantico_" set ESPERADO=4
if "!NOME:~0,9!"=="execucao_"  set ESPERADO=5

if not exist "!ENTRADA!" set "ENTRADA=nul"
if "%VERBOSO%"=="-v" (
    echo.
    echo ---------------------------------------------------------- %~nx1
    .\miniport.exe "!ARQ!" < "!ENTRADA!"
) else (
    .\miniport.exe "!ARQ!" < "!ENTRADA!" >nul 2>&1
)
set COD=!errorlevel!

if "!COD!"=="!ESPERADO!" (
    set /a PASSOU+=1
    echo [OK]    %~nx1   ^(codigo !COD!^)
) else (
    set /a FALHOU+=1
    echo [FALHA] %~nx1   ^(esperado !ESPERADO!, obtido !COD!^)
)
exit /b 0
