# Struct values

A meeting holds two times, and each time is a struct too. One function returns a struct,
another one compares two of them.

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
planning: 09:45 to 11:15
The new end is noon.
```

The tests end with this line:

```text
100% tests passed out of 1
```
