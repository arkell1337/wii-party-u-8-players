#!/bin/bash
# build.sh <game dump> [extra compiler flags]
# Patches your own copy of the game: program files into build/code, new outfits into build/content.
set -e
[ -f "$1/code/nexpy.rpx" ] || { echo "usage: ./build.sh <game dump>   (the folder that holds code, content and meta)"; exit 1; }
GAME=$(realpath "$1"); shift; cd "$(dirname "$0")"
(cd "$GAME/code" && sha256sum --quiet -c "$OLDPWD/src/originals.sha256") || { echo "These are not the program files of the European version (WUP-P-ANXP) this patch is made for."; exit 1; }

rm -rf build/code build/content build/obj; mkdir -p build/code build/content build/obj
python3 tools/make_digits.py "$GAME" build/digits.h
python3 tools/make_shirts.py "$GAME" build/content

CC="clang --target=powerpc-unknown-eabi -mcpu=750 -O2 -ffreestanding -fno-builtin -fno-pic -fno-asynchronous-unwind-tables -Wall -Wno-unused-function -Wno-unused-but-set-variable -Ibuild"
for m in nexpy.rpx menu.rpl npg001.rpl npg002.rpl npg003.rpl npg009.rpl npg027.rpl; do
  n=${m%.*}; $CC "$@" -c src/${n}_8p.c -o build/obj/$n.o
  # Cemu hangs on this instruction, and clang likes it
  if llvm-objdump -d --no-show-raw-insn build/obj/$n.o | grep -qw crnand; then echo "ERROR: src/${n}_8p.c compiles to crnand, which Cemu does not know; word that condition differently"; exit 1; fi
  edit=(); [ -f src/${n}_8p.edit ] && edit=(src/${n}_8p.edit)
  python3 tools/rplpatch.py "$GAME/code/$m" build/code/$m build/obj/$n.o "${edit[@]}"
  python3 tools/rplcheck.py "$GAME/code/$m" build/code/$m
done
echo "Done: build/code and build/content"
