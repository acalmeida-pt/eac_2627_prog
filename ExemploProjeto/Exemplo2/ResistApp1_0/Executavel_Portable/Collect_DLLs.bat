@echo off
setlocal
REM Tenta copiar DLLs tipicas do MSYS2/MinGW para o pacote portable.
REM Ajusta o caminho se o teu MSYS2 estiver noutro sitio.

set ROOT=%~dp0
set DEST=%ROOT%_dlls_aqui
set MINGW=C:\msys64\mingw64\bin

if not exist "%DEST%" mkdir "%DEST%"

if not exist "%MINGW%" (
  echo Nao encontrei %MINGW%
  echo Se tens MSYS2 noutro sitio, edita este ficheiro e muda a variavel MINGW.
  pause
  exit /b 1
)

for %%F in (libhpdf.dll libncursesw6.dll libwinpthread-1.dll) do (
  if exist "%MINGW%\%%F" (
    copy /Y "%MINGW%\%%F" "%DEST%" >nul
    echo Copiado: %%F
  ) else (
    echo Em falta no teu MINGW: %%F
  )
)

echo.
echo Concluido. As DLLs estao em: %DEST%
echo Se ao testar noutro PC aparecer outra DLL em falta, copia tambem para esta pasta.
pause
endlocal
