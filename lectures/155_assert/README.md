# Assertions

The program takes a discount from a price. A wrong number of the user gets a message, and
`assert` stops the program when our own code calls the function with a wrong number.

## Build

```sh
cmake -S . -B build
cmake --build build
```

With `-DCMAKE_BUILD_TYPE=Release` behind the first command, the compiler leaves out every
`assert`.

## Run

```sh
./build/main 25
./build/main 120
cd build
ctest --output-on-failure
```

## Output

```text
price: 1500 cents
```

`./build/main 120` prints an error:

```text
Only 0 to 100 percent.
```

The tests end with this line:

```text
100% tests passed out of 1
```
