# Structures

A `struct` holds the data of one machine, and an array of them says which need a
service.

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
press: service is due
saw: service is due
due: 2 of 3
drill: 40 of 200 hours
```

The tests end with this line:

```text
100% tests passed out of 1
```
