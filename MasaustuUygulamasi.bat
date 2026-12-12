@echo off
setlocal EnableExtensions
title Kampus Agi - Masaustu uygulamasi
cd /d "%~dp0"

echo.
echo  =====================================================
echo   KAMPUS AGI - masaustu uygulamasi hazirlaniyor
echo  =====================================================
echo   Bu dosya programi "Release" olarak derler, masaustune ve
echo   Baslat menusune "Kampus Agi" kisayolu koyar. Sonra programi
echo   Visual Studio acmadan, kisayola cift tiklayarak acabilirsin.
echo   (Calisan Kampus Agi penceresi varsa once onu kapat.)
echo.

rem ---------------------------------------------------------------
rem 1) Visual Studio'nun derleyicisini (MSBuild) bul
rem ---------------------------------------------------------------
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo  [HATA] Visual Studio bulunamadi.
    goto :son
)
set "MSBUILD="
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -prerelease -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do set "MSBUILD=%%i"
if not defined MSBUILD (
    echo  [HATA] MSBuild bulunamadi. Visual Studio Installer'da "C++ ile masaustu gelistirme" kurulu olmali.
    goto :son
)

rem ---------------------------------------------------------------
rem 2) Release x64 olarak derle
rem ---------------------------------------------------------------
echo  [1/3] Derleniyor (Release x64). Bu bir-iki dakika surebilir...
"%MSBUILD%" "%~dp0Campus_Reservation_Network.vcxproj" /p:Configuration=Release /p:Platform=x64 /p:SolutionDir="%~dp0\" /m /v:minimal /nologo
if errorlevel 1 (
    echo.
    echo  [HATA] Derleme basarisiz oldu. Yukaridaki kirmizi satirlarin ekran goruntusunu Claude'a gonder.
    goto :son
)

set "EXE=%~dp0x64\Release\Campus_Reservation_Network.exe"
if not exist "%EXE%" (
    echo  [HATA] Program dosyasi bulunamadi: %EXE%
    goto :son
)

rem ---------------------------------------------------------------
rem 3) Masaustu ve Baslat menusu kisayolu (proje klasorundeki data/ kullanilir)
rem ---------------------------------------------------------------
echo  [2/3] Kisayollar olusturuluyor...
powershell -NoProfile -ExecutionPolicy Bypass -Command "$n = 'Kamp' + [char]0xFC + 's A' + [char]0x11F + [char]0x131; $w = New-Object -ComObject WScript.Shell; foreach ($d in @([Environment]::GetFolderPath('Desktop'), [Environment]::GetFolderPath('Programs'))) { $s = $w.CreateShortcut((Join-Path $d ($n + '.lnk'))); $s.TargetPath = $env:EXE; $s.WorkingDirectory = (Split-Path $env:EXE -Parent); $s.IconLocation = $env:EXE + ',0'; $s.Description = 'Kampus Agi - rezervasyon, harita ve takas'; $s.Save() }"
if errorlevel 1 (
    echo  [UYARI] Kisayol olusturulamadi; programi su dosyadan acabilirsin:
    echo          %EXE%
)

echo  [3/3] Tamam! Masaustundeki "Kampus Agi" simgesine cift tikla.
echo         Windows aramasina "Kampus" yazinca da cikar.
echo.
start "" "%EXE%"

:son
echo.
pause
