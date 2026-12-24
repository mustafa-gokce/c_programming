# Character functions

The program counts the letters, digits and spaces of its input with `ctype.h`. A function
makes capital letters with `toupper`.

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

After the heading, type `Room 12, floor 3.` and Enter, then Ctrl+D to end the input:

```text
CHARACTERS
Room 12, floor 3.
letters: 9
digits: 3
spaces: 4
others: 2
```

The new line of Enter counts as a space.

The tests end with this line:

```text
100% tests passed out of 1
```
