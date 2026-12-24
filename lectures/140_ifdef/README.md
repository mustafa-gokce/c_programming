# Conditional compilation

`LOG` prints the file, the line and a text only when the program is compiled with
`-DDEBUG`.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o main
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type -DDEBUG \
  main.c -o main_debug
```

In PowerShell type the second command on one line, without the `\`.

## Run

```sh
./main
./main_debug
```

## Output

```text
total: 370 cents
```

`./main_debug` tells its steps too:

```text
main.c:11: adding the prices
total: 370 cents
main.c:14: done
```
