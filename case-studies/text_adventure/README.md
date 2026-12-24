# Text adventure

A small text adventure for the terminal: rooms are structs, and the ways are pointers.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/lighthouse
cd build
ctest --output-on-failure
```

## Output

```text
You are on the beach.
You are in the hall.
You are in the kitchen.
```

The tests end with this line:

```text
100% tests passed out of 1
```
