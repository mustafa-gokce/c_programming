# Loan list

A program that keeps a list of borrowed things: who has what, and since which day.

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
> add anna drill 12
> add ben tent 3
> list
 1 anna         drill        day  12
 2 ben          tent         day   3
> back 1
> list
 1 ben          tent         day   3
> quit
```

The tests end with this line:

```text
100% tests passed out of 4
```
