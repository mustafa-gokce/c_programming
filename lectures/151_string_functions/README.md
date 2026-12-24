# String functions

The program works on one line of a log: `strncmp` compares its start, `strstr` searches a
word, and `strtok` splits it into its fields.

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
an error
found: disk full
field 0: ERROR
field 1: backup
field 2: disk full
line: ERROR
```

The tests end with this line:

```text
100% tests passed out of 1
```
