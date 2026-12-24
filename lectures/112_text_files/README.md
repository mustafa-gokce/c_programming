# Text files

The program asks for the kilometres of a ride and adds them as a line to `rides.txt`.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o main
```

## Run

```sh
./main
```

## Output

With `12` typed:

```text
Kilometres today: 12
Added to rides.txt.
```
