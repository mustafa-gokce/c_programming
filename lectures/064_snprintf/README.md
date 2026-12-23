# Format strings

`snprintf` builds the label of a product and never writes past the end of the array.
The label is too long on purpose, so it is cut off.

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
hammer dril
Cut off, the length is 17.
```

The tests end with this line:

```text
100% tests passed out of 1
```
