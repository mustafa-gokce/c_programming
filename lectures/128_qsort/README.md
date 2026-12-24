# Sort arrays with qsort

`qsort` sorts numbers and machines, each with its own compare function.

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
numbers: 7 7 23 40 100
drill: 40 hours
lathe: 40 hours
saw: 104 hours
press: 480 hours
```

The tests end with this line:

```text
100% tests passed out of 1
```
