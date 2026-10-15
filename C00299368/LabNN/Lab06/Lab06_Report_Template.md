# Lab 06 — Report

**Full Name:** Leo Bolaks
**Student ID:** C00299368

## Build, test, coverage

```
cmake -S . -B build
cmake --build build --target lab06_tests
./build/lab06_tests --gtest_color=yes

cmake -S . -B build-cov -DCMAKE_CXX_FLAGS="--coverage" \
                        -DCMAKE_EXE_LINKER_FLAGS="--coverage"
cmake --build build-cov --target lab06_tests
./build-cov/lab06_tests
gcov -b -r build-cov/CMakeFiles/discount.dir/src/discount.cpp.gcno > coverage_summary.txt
```

## Coverage criteria

Predicate-coverage rows used:  (0,0,1), (0,1,0)
Clause-coverage rows used:  (1,0,0), (1,1,0), (0,1,1)
Tests reported / passed:  3 / 3

## Coverage summary (paste the tail of coverage_summary.txt)

```
No executable lines
```

## Report (250-500 words)

Explain the difference between Predicate Coverage and Clause Coverage. Give a pair of rows from the truth table that satisfies Predicate Coverage but not Clause Coverage, and say which clause is left unexercised. Then describe what gcov reported for `discount.cpp`: did your suite reach 100 % line coverage, 100 % branch coverage, or both, and what is the difference between those two numbers?

Predicate coverage is basically the result from the entire if block, in this case being true or false, the predicate is only the result from the if being tested and to achieve full predicate coverage you'd need to get both true and false as the total result. Clause coverage is actually testing the variables in the if block and making sure they are all able to flip properly between true and false, you can get full predicate coverage without full clause coverage in a lot of cases, with this being an example.

Example: row(0,1,0) and row(0,1,1) achieve full predicate coverage because the predicate returned is both true and false, the reason clause coverage wasn't achieved is because the first 2 variables stayed the same in both cases, the first always stayed false and the second always stayed true, to achieve full clause coverage aswell we would need to include the following row: row(1,0,0), now this achieves full clause coverage as the first 2 variables swapped from their respective false and true into true and false.

gcov didn't report anything.

## Screenshots

* `screenshots/vscode.png`
* `screenshots/terminal.png`
