# Text adventure

A small text adventure for the terminal: rooms are structs, and the ways are pointers.
`quit` ends the game.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/lighthouse
cd build
ctest --output-on-failure
```

## Output

A short game, the words behind `Command:` are typed:

```text
You are on the beach.
Command: north
You are in the hall.
Command: east
You are in the kitchen. There is a key.
Command: take key
You take the key.
Command: quit
```

The tests end with this line:

```text
100% tests passed out of 1
```
