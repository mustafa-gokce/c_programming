# Sum, count and maximum

The program reads the rain of some days and prints the days, the sum and the maximum.
Type `-1` to end the input.
`tries.c` gives three tries for a number from 1 to 10, with `break` and `continue`.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra main.c -o main
gcc -std=c99 -pedantic-errors -Wall -Wextra tries.c -o tries
```

## Run

```sh
./main
./tries
```

## Output

With four numbers typed:

```text
Rain in mm, -1 ends:
4
12
7
-1
days: 3
sum: 23 mm
wettest: 12 mm
```

`./tries` with two wrong numbers and a right one:

```text
A number from 1 to 10:
0
Only 1 to 10.
A number from 1 to 10:
11
Only 1 to 10.
A number from 1 to 10:
7
You chose 7.
```
