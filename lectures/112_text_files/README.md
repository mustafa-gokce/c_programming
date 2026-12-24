# Text files

The program asks for the kilometres of a ride and adds them as a line to `rides.txt`.
`sum.c` reads this file and adds up its lines. It needs `Line.c` and `Number.c`, so
CMake builds it.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/main
./build/sum
```

## Output

`./build/main` with `12` typed:

```text
Kilometres today: 12
Added to rides.txt.
```

`./build/sum` after that:

```text
Total: 12 kilometres
```
