# malloc and free

The program asks how many votes there are and gets memory for them on the heap.
`after_free.c` is wrong on purpose: it uses memory after `free`, and the sanitizer
reports it.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type \
  -fsanitize=address,undefined -fno-sanitize-recover=all main.c -o main
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type \
  -fsanitize=address,undefined -fno-sanitize-recover=all after_free.c -o after_free
```

Windows GCC has no sanitizers: there, type each command on one line without the two -f
options.

## Run

```sh
./main
./after_free
```

## Output

With three votes typed, the address is different on your computer:

```text
How many votes? 3
Vote 1: 4
Vote 2: 5
Vote 3: 3
average: 4.0
votes at 0x602000000010
```

The report of the sanitizer has this line, the path of your folder is left out here:

```text
SUMMARY: AddressSanitizer: heap-use-after-free after_free.c:24 in main
```
