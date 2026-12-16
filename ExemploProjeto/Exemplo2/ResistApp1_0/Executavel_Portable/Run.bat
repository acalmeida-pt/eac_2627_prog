@echo off
setlocal
REM Arranca a aplicacao com PATH preparado para gnuplot portable (se existir).
REM Estrutura esperada:
REM   Executavel_Portable\App\circuit_app.exe
REM   Executavel_Portable\App\data\...
REM   Executavel_Portable\gnuplot\bin\gnuplot.exe (opcional, mas recomendado)
REM   Executavel_Portable\_dlls_aqui\*.dll (opcional)

set ROOT=%~dp0
set APP=%ROOT%App
set GP=%ROOT%gnuplot\bin
set DLL=%ROOT%_dlls_aqui

REM Garante que o programa encontra gnuplot e DLLs, se estiverem no pacote
set PATH=%GP%;%DLL%;%APP%;%PATH%

cd /d "%APP%"
start "AplicacaoCircuitos" "%APP%\circuit_app.exe"
endlocal
