# Bit flags

Single bits of one number switch text styles on and off with `|`, `&`, `~` and `^`.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/main
cd build
ctest --output-on-failure
```

## Output

```text
after set 5
after clear 4
after toggle 6
italic is on
```

The tests end with this line:

```text
100% tests passed out of 1
```
