# Manage lockers

Functions find a free locker, take it and give it back. Tests check them.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
cd build
ctest --output-on-failure
./test_Lockers
```

## Output

The tests end with this line:

```text
100% tests passed out of 1
```

The test program itself prints:

```text
checks: 11, failed: 0
```
