# Text adventure

A small text adventure for the terminal: rooms are structs, and the ways are pointers.
The lamp room is locked, and its key lies in another room.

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
Command: north
The door is locked.
Command: east
You are in the kitchen. There is a key.
Command: take key
You take the key.
Command: west
You are in the hall.
Command: north
You are in the lamp room.
You switch on the lamp. You win!
```

The tests end with this line:

```text
100% tests passed out of 1
```
