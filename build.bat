@echo off
rem Builds DS2DurabilityScale.dll with Visual Studio 2022 (C++ x64 tools).
rem Uses a clean PATH because vcvars64 can choke on parentheses in a long PATH.
set "PATH=C:\Windows\System32;C:\Windows;C:\Windows\System32\Wbem"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
cd /d "%~dp0"
cl /nologo /O2 /EHsc /LD /MT /W3 src\DS2DurabilityScale.cpp /Fo"%TEMP%\\" /link /OUT:DS2DurabilityScale.dll /MACHINE:X64
exit /b %errorlevel%