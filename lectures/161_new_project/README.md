# Flash cards

The program asks the questions of a file, one `question;answer` on each line. It counts
the right answers.
Later, not in this first version: ask in a random order, repeat the wrong cards and save
the score.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

```sh
./build/cards words.txt
cd build
ctest --output-on-failure
```

## Output

With three answers typed:

```text
water: agua
Right.
bread: pan
Right.
house: case
Wrong, it is casa.
2 of 3
```

The tests end with this line:

```text
100% tests passed out of 1
```
