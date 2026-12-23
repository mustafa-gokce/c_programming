# Arrays

An array holds the rain of a week, and the program draws one bar for each day.
`too_far.c` is wrong on purpose: its loop goes one day too far, and the sanitizer
reports it.

## Build

```sh
gcc -std=c99 -pedantic-errors -Wall -Wextra -Werror=return-type main.c -o main
gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type \
  -fsanitize=address,undefined -fno-sanitize-recover=all too_far.c -o too_far
```

Windows GCC has no sanitizers: there, the second command does not work.

## Run

```sh
./main
./too_far
```

## Output

```text
days: 7
#### 4
 0
############ 12
####### 7
 0
### 3
######### 9
```

The report of the sanitizer starts with this line:

```text
too_far.c:10:15: runtime error: index 7 out of bounds for type 'int [7]'
```
