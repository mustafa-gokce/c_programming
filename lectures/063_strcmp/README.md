# Compare strings

The program asks a question and compares the answer with `strcmp`.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/main
cd build
ctest --output-on-failure
```

## Output

With `yes` typed:

```text
Continue? yes
The answer is yes.
```

The tests end with this line:

```text
100% tests passed out of 1
```
