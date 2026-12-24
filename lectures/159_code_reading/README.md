# Explore an unknown program

The program prints one column of a text file. A line that starts with `#` is left out.
It is written in another style than the course, to practise reading unknown code.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type column.c -o column
```

## Run

```sh
./column people.txt 2
```

## Output

```text
drill
tent
-
```
