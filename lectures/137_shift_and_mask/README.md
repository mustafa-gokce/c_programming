# Shift and mask

A color of three bytes stands in one `uint32_t`: shifts and a mask take it apart and put
it together.
`shift.c` is wrong on purpose: it shifts too far, and the sanitizer reports it.

## Build

```sh
cmake -S . -B build
cmake --build build
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type \
  -fsanitize=address,undefined -fno-sanitize-recover=all shift.c -o shift
```

Windows GCC has no sanitizers: there, the last command does not work.

## Run

```sh
./build/main
./shift
cd build
ctest --output-on-failure
```

## Output

```text
255 128 32
```

The tests end with this line:

```text
100% tests passed out of 1
```

The report of the sanitizer:

```text
shift.c:9:24: runtime error: shift exponent 40 is too large for 32-bit type 'unsigned int'
```
