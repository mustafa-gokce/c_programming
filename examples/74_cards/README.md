# Flash cards

The program reads cards from a text file, one `question;answer` on each line, asks each question and counts the right answers.

Build, test and run, in this folder:

```sh
cmake -S . -B build
cmake --build build
cd build
ctest --output-on-failure
./main ../words.txt
```

Later, not in this first version: ask in a random order, repeat the wrong cards, save the score.
