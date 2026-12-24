# Memory ownership

A function copies a text into new memory, and its caller frees it. Tests check it.

## Build

```sh
cmake -S . -B build-san \
  -DCMAKE_C_FLAGS="-fsanitize=address,undefined -fno-sanitize-recover=all"
cmake --build build-san
```

Windows GCC has no sanitizers: there, use `build` as the folder, without
`-DCMAKE_C_FLAGS`.

## Run

```sh
cd build-san
ctest --output-on-failure
./test_Copy
```

## Output

The tests end with this line:

```text
100% tests passed out of 1
```

The test program itself prints:

```text
checks: 2, failed: 0
```
