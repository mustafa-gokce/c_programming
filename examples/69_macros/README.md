# Macro pitfalls

Two mistakes with macros: `DOUBLE` has no brackets on purpose, and `SQUARE` calls a function two times.

Build and run, in this folder:

```sh
cmake -S . -B build
cmake --build build
./build/main
```

See what the compiler sees:

```sh
gcc -std=c99 -E -P main.c | tail -n 12
```
