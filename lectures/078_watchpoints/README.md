# Watchpoints

A value changes through a pointer. A watchpoint of gdb stops the program at that moment.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o main
```

## Run

```sh
./main
gdb -q ./main
```

In gdb, `break main`, `run` and `watch score` set the watchpoint, `continue` goes to the
change.

## Output

```text
score 7
lives 3
score 8
lives 3
```
