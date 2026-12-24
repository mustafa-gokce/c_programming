# Shift and mask

A color of three bytes in one `uint32_t`: shifts and a mask take it apart and put it together.
`shift.c` shifts too far on purpose, and the sanitizer reports it.

Build and test, in this folder:

```sh
cmake -S . -B build
cmake --build build
cd build
ctest --output-on-failure
./main
```

The wrong program (Ubuntu only, type `cd ..` first):

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type -fsanitize=address,undefined -fno-sanitize-recover=all shift.c -o shift
./shift
```
