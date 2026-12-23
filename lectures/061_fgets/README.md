# Read a line

The program reads a name with `fgets` and prints it in a frame.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/main
```

## Output

With one name typed:

```text
Name: Ada Lovelace
+--------------+
| Ada Lovelace |
+--------------+
```
