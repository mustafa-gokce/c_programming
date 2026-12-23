# Macros

`#define` gives a name to a number and to a short calculation. The result is the exit
status.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -Werror=return-type main.c -o main
```

## Run

```sh
./main
echo $?
```

In the place of `echo $?` type `echo $LASTEXITCODE` in PowerShell, `echo %errorlevel%`
in cmd.

## Output

`main` prints nothing, `echo $?` shows its exit status:

```text
120
```

The last lines of `gcc -std=c99 -E -P main.c`, with the number in the place of the
macro:

```text
int main(void)
{
    return ((2) * 60);
}
```
