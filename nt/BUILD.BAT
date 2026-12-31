@echo off
rem Native Windows Borland C++ 5.0 (BCC32 + TLINK32) build for RALCLR.DLL (Worldgroup 3.x NT)
if "%BC5%"=="" set BC5=C:\BC5
if "%WGDEV%"=="" set WGDEV=C:\WGDEV
if not exist obj mkdir obj
if not exist out mkdir out
set CFLAGS=-c -3 -Od -k- -a4 -K -w- -DGCWINNT -DBTVFILE=DFAFILE -DMSGFILE=HMCVFILE -Dfar= -D_far= -D__far= -Dnear= -Dhuge=
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\SRC -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\RALCLR.obj ..\SRC\RALCLR.C
if errorlevel 1 exit /b 1
%BC5%\BIN\TLINK32 -V3.10 -Tpd -ap -m -s -L%BC5%\LIB %BC5%\LIB\c0d32.obj obj\RALCLR.obj,out\RALCLR.DLL,out\RALCLR.MAP,%BC5%\LIB\cw32mti.lib+%BC5%\LIB\import32.lib+%WGDEV%\LIB\wgserver.lib+%WGDEV%\LIB\galgsbl.lib+%WGDEV%\LIB\galme.lib,RALCLR.DEF
if errorlevel 1 exit /b 1
if exist *.MSG %WGDEV%\BIN\WGSMSX.EXE *.MSG
echo Built out\RALCLR.DLL
