# Structures

A `struct` holds the data of one machine, and functions get a pointer to it.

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
press: 488 of 500 hours
press: service is due
```

The tests end with this line:

```text
100% tests passed out of 1
```
