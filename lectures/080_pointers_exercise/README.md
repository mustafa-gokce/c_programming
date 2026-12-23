# Return two results

One function gives the smallest and the largest value through two pointers.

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
lowest -2, highest 7
```

The tests end with this line:

```text
100% tests passed out of 1
```
