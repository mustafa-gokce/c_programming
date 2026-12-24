# Text and binary files

The program stores one number as text and as bytes, and reads both back.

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
number.txt: 7 bytes
number.bin: 4 bytes
From text: 1000000
From bytes: 1000000
```
