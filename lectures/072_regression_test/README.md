# Regression test

The program prints the warmest day of a week of frost. A test keeps a mistake from
coming back.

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
Warmest: -3
```

The tests end with this line:

```text
100% tests passed out of 1
```
