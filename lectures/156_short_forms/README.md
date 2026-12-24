# Short forms

Each short form of C stands beside its long form, such as `if (!dot)` beside
`if (dot == NULL)`. Both give the same result. Two of the short forms, `+=` and `|=`,
are also forms of this course.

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
250 250
1 1
15 15
1 1
7 7
10 10
no dot
no dot
4 4
8 8
3 3
3 3
```
