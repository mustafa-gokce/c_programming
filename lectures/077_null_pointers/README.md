# Null pointers

A search returns the address of an element, or `NULL` when there is none.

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
not found
```

The tests end with this line:

```text
100% tests passed out of 1
```
