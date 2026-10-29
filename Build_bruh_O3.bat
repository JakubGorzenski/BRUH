@echo off
goto start
:loop
pause
:start
cls

clang.exe -flto -O3 -mwindows %1 @build_flags.txt
rem -march=native
a.exe

goto loop