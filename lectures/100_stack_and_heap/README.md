# Stack and static memory

The program prints the addresses of local and static variables, to show where they live.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o main
```

## Run

```sh
./main
```

## Output

One run as an example, the addresses are different on your computer:

```text
price     0x7ffde91e66c0
quantity  0x7ffde91e66c4
stock     0x559b5a905010
saleCount 0x559b5a905018
call 1
call 2
call 3
```
