# Caesar cipher

Every letter of a line moves a few places forward in the alphabet.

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

With one line typed:

```text
Text: Meet at Zoo Road 9.
Phhw dw Crr Urdg 9.
```

The tests end with this line:

```text
100% tests passed out of 1
```
