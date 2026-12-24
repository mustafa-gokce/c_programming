# Conditional compilation

`LOG` prints the file, the line and a text when the program is compiled with `-DDEBUG`. Without it, `LOG` is empty.

Build and run, in this folder:

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type main.c -o main
./main
```

The same with the messages:

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type -DDEBUG main.c -o main
./main
```
