@echo off
setlocal

set BUILD=bin
set BIN=path_tracer.exe

if exist %BUILD% (
    rmdir /s /q %BUILD%
)
mkdir %BUILD%

zig cc src\main.c -o %BUILD%\%BIN% -std=c11 -O3 -lm

endlocal