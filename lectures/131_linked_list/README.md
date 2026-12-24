# Linked list

Packets form a linked list: each one points to the next. Tests check the functions.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
cd build
ctest --output-on-failure
./test_Packet
```

## Output

The tests end with this line:

```text
100% tests passed out of 1
```

The test program itself prints:

```text
checks: 27, failed: 0
```
