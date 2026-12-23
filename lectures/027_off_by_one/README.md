# Off-by-one errors

The program sets the posts of a fence and counts them: the last post is easy to miss.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra main.c -o main
```

## Run

```sh
./main
```

## Output

```text
post at 0 m
post at 2 m
post at 4 m
post at 6 m
post at 8 m
post at 10 m
6 posts
```
