# Arrays as function parameters

Functions get an array and its length, and work on the values.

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
sum: 35 mm
largest: 12 mm
```

The tests end with this line:

```text
100% tests passed out of 1
```
