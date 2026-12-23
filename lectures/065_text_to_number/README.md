# Convert text to numbers

The program asks for a floor until the line that was typed is a whole number.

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

With a wrong answer and a right one:

```text
Floor: two
That is not a number.
Floor: 2
Going to floor 2.
```

The tests end with this line:

```text
100% tests passed out of 1
```
