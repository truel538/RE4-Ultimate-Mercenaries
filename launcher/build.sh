#!/bin/bash
set -e; cd "$(dirname "$0")"; mkdir -p build
for l in kernel32 user32 gdi32 shell32 ole32 advapi32; do llvm-dlltool -m i386:x86-64 -d $l.def -l build/$l.lib; done
llvm-rc /no-preprocess /fo build/l.res launcher.rc
clang --target=x86_64-pc-windows-msvc -O2 -fno-exceptions -fno-rtti -fno-builtin -fno-math-errno -fms-extensions -mno-stack-arg-probe -Xclang -fno-threadsafe-statics -w -c win.cpp -o build/w.obj
lld-link /release /nodefaultlib /entry:entrada /subsystem:windows,6.01 /machine:x64 /dynamicbase /highentropyva /nxcompat /stack:4194304,1048576 build/w.obj build/l.res build/*.lib "/out:build/RE4 Ultimate Mercenaries.exe"
ls -la build/*.exe
