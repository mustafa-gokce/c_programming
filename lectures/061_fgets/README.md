# Read a line

The program reads names, line by line, and prints each one in a frame until the input
ends.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/main
```

Ctrl+D ends the input on Ubuntu, Ctrl+Z and Enter on Windows.

## Output

With one name typed, and then the end of the input:

```text
Name: Ada Lovelace
+--------------+
| Ada Lovelace |
+--------------+
Name: 
```
