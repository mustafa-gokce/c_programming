# Error codes

The program reads an exchange rate from the file `rate.txt`. When a file cannot be opened,
`perror` prints the reason that `errno` holds, and `exit` ends the program.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/main rate.txt
./build/main missing.txt
cd build
ctest --output-on-failure
```

## Output

```text
50 euros are 54.00 dollars
```

`./build/main missing.txt` prints an error:

```text
missing.txt: No such file or directory
```

The tests end with this line:

```text
100% tests passed out of 1
```
