@echo off
set "PATH=C:\Windows\System32;C:\Windows;C:\Windows\System32\Wbem"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "%~dp0"
cl /nologo /O2 /EHsc /LD /MT /W3 DS2DurabilityScale.cpp /link /OUT:DS2DurabilityScale.dll /MACHINE:X64
exit /b %errorlevel%
