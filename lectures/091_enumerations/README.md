# Enumerations and switch

An `enum` names four directions, and `switch` gives the opposite of each one.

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
north
east
south
west
```

The tests end with this line:

```text
100% tests passed out of 1
```
