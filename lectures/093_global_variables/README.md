# Global variables

One table of machines is shared by several source files with `extern`.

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
service due: 1
after the service: 0
```

The tests end with this line:

```text
100% tests passed out of 1
```
