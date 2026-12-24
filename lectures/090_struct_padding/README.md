# Struct layout and padding

The program prints where each member of a struct lies and how large the struct is.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o main
```

## Run

```sh
./main
```

## Output

```text
sensor: 0
minute: 4
unit: 8
value: 16
size: 24
compact size: 16
```
