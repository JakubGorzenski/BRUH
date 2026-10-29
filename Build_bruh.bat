@echo off
goto start
:loop
pause
:start
cls

clang.exe %1 -gcodeview -Wl,/debug,/pdb:a.pdb -g @build_flags.txt

rem -fsanitize=address 
a.exe

goto loop