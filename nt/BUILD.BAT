@echo off
rem Native Windows Borland C++ 5.0 (BCC32 + TLINK32) build for NTHORDER.DLL (Worldgroup 3.x NT)
if "%BC5%"=="" set BC5=C:\BC5
if "%WGDEV%"=="" set WGDEV=C:\WGDEV
if not exist obj mkdir obj
if not exist out mkdir out
set CFLAGS=-c -3 -Od -k- -a4 -WM -D_RTLDLL -K -w- -DGCWINNT -Dbtvblk=dfablk -DBTVFILE=DFAFILE -DMSGFILE=HMCVFILE -Dfar= -D_far= -D__far= -Dnear= -Dhuge=
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\SRC -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\OCWORLD.obj ..\SRC\OCWORLD.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\SRC -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\OCNEWS.obj ..\SRC\OCNEWS.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\SRC -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\NTHORDER.obj ..\SRC\NTHORDER.C
if errorlevel 1 exit /b 1
%BC5%\BIN\BCC32 %CFLAGS% -I. -I..\SRC -I%WGDEV%\INC -I%BC5%\INCLUDE -oobj\wg3_compat.obj wg3_compat.c
if errorlevel 1 exit /b 1
%BC5%\BIN\TLINK32 -V3.10 -Tpd -ap -m -s -L%BC5%\LIB %BC5%\LIB\C0D32.OBJ obj\OCWORLD.obj+obj\OCNEWS.obj+obj\NTHORDER.obj+obj\wg3_compat.obj,out\NTHORDER.DLL,out\NTHORDER.MAP,%BC5%\LIB\CW32MTI.LIB+%BC5%\LIB\IMPORT32.LIB+%WGDEV%\LIB\wgserver.lib+%WGDEV%\LIB\galgsbl.lib+%WGDEV%\LIB\galme.lib,NTHORDER.DEF
if errorlevel 1 exit /b 1
if exist NTHORDER.MSG %WGDEV%\BIN\WGSMSX.EXE NTHORDER.MSG
echo Built out\NTHORDER.DLL
