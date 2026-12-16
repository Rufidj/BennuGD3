# 24 - User module

A module of your own, in C, that uses an external library. It works in both targets with the same output.

| file | what it is |
|---|---|
| `extlib/` | the third party library (`libmini`) |
| `vec2.c`, `vec2.h` | your functions, plain C |
| `libmod_vec2.c`, `libmod_vec2_exports.h` | the module for `bgd3i`: exported functions and variables |
| `libmod_vec2.bgdn` | the same module for `bgd3c -t c`: translation and build directives |
| `vec2_demo.prg` | a program that uses it |

Build and run, from this folder (`ROOT` is the BGD3 tree, `BIN` the folder with `bgd3c`):

```sh
ROOT=../..
BIN=$ROOT/build/linux-gnu/bin
export LD_LIBRARY_PATH=.:$BIN

# 1. the external library
mkdir -p extlib/lib
gcc -O2 -fPIC -Iextlib/include -c extlib/src/mini.c -o extlib/lib/mini.o
ar rcs extlib/lib/libmini.a extlib/lib/mini.o

# 2. the module for bgd3i (the file is libmod3_vec2, the program says import "libmod_vec2")
gcc -O2 -fPIC -shared -DUSE_SDL2_GPU=1 -I$ROOT/bgdapps/include -I$ROOT/bgdapps/bgdrtm -I$ROOT/bgdcore/include -I. -Iextlib/include \
    libmod_vec2.c vec2.c -Lextlib/lib -lmini -L$BIN -lbgd3rtm -lm -o libmod3_vec2.so

# 3. interpreted
$BIN/bgd3c vec2_demo.prg -o vec2_demo.dcb3 && $BIN/bgd3i vec2_demo.dcb3

# 4. native C: a CMake project
$BIN/bgd3c -t c --project project vec2_demo.prg
cmake -S project -B project/build && cmake --build project/build && ./project/build/vec2_demo
```

`scripts/bgd3/native/modulo_usuario.sh` runs all of this (plus Windows) and compares the outputs.
The smallest template, without an external library, is `bgdmodules/libmod_example`.
