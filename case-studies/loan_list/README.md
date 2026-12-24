# Loan list

A program that keeps a list of borrowed things: who has what, and since which day.
`damaged.txt` has a day that no year has: `load damaged.txt` must refuse the file.
`nozero.bin` has a name without its null terminator: `import nozero.bin` must refuse the
file.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/loans
cd build
ctest --output-on-failure
```

## Output

A short session, the words behind `>` are typed:

```text
> help
add NAME THING DAY
list
sort
back NUMBER
save FILE
load FILE
export FILE
import FILE
help
quit
> add anna drill 12
> add ben tent 3
> sort
> list
 1 ben          tent         day   3
 2 anna         drill        day  12
> load damaged.txt
Line 2 is wrong.
> import nozero.bin
Cannot read the file.
> quit
```

The tests end with this line:

```text
100% tests passed out of 5
```
