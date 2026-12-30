#!/bin/bash
set -e; cd "$(dirname "$0")"; mkdir -p build
llvm-dlltool -m i386 -k -d src/kernel32.def -l build/kernel32.lib
llvm-dlltool -m i386 -k -d src/winmm.def -l build/winmm.lib
llvm-dlltool -m i386 -k -d src/user32.def -l build/user32.lib
clang --target=i686-pc-windows-msvc -O1 -fno-exceptions -fno-rtti -fno-builtin -mno-sse -fms-extensions -Xclang -fno-threadsafe-statics -Wall -Wno-unused -c src/mercenario.cpp -o build/m.obj
llvm-rc /no-preprocess /fo build/mod.res src/mod.rc
lld-link /dll /release /nodefaultlib /safeseh:no /entry:DllMain@12 /def:src/exports.def /subsystem:windows,5.01 /machine:x86 /dynamicbase build/m.obj build/mod.res build/kernel32.lib build/winmm.lib build/user32.lib /map:build/m.map /out:build/X3DAudio1_7.dll
