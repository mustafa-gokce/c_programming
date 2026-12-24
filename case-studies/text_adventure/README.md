# Text adventure

A small text adventure for the terminal: rooms are structs, and the ways are pointers.
The lamp room is locked, and its key lies in another room. `save` writes the game into
`game.sav`, `load` reads it.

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
You are on the beach. There is a shell.
Command: take shell
You take the shell.
Command: north
You are in the hall.
Command: save
Game saved.
Command: south
You are on the beach.
Command: load
Game loaded.
Command: look
You are in the hall.
Command: quit
```

The tests end with this line:

```text
100% tests passed out of 2
```
