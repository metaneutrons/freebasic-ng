#!/usr/bin/env bash
# Check the object as well as the executable. Some linkers default to a
# non-executable stack even if the assembler input omitted the note.
set -euo pipefail
export LC_ALL=C
fbc=$1
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
echo 'sub probe() : end sub' > probe.bas

check_stack() {
    local arch=$1 backend=$2 bits=$3 emulation=$4
    "$fbc" -target linux -arch "$arch" -gen "$backend" -r -c probe.bas -o probe.asm
    as "--$bits" probe.asm -o probe.o
    readelf -SW probe.o | grep -E '\.note\.GNU-stack +PROGBITS +[^ ]+ +[^ ]+ +0+ +00 +0 +0 +'
    ld -m "$emulation" -e PROBE probe.o -o probe
    readelf -lW probe | grep -E 'GNU_STACK .* RW +0'

    "$fbc" -target win32 -arch "$arch" -gen "$backend" -r -c probe.bas -o win.asm
    if grep -F '.note.GNU-stack' win.asm; then
        echo "Unexpected ELF section in Windows $arch output" >&2
        exit 1
    fi
}

check_stack x86 gas 32 elf_i386
check_stack x86_64 gas64 64 elf_x86_64
