@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
cl /std:c11 /W4 /O2 src\list.c src\array_utils.c src\pass_demo.c src\main.c /Fe:project1.exe
