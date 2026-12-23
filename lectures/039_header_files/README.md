# Header and source files

The program works out the minutes between two times of a day.
The functions stand in `Minutes.c`, their declarations in `Minutes.h`.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -Werror=return-type main.c Minutes.c -o main
```

## Run

```sh
./main
```

## Output

```text
90 minutes
1 h 30 min
25:00 gives -1
```
