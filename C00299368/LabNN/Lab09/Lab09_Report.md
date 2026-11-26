# Lab 09 — Report

**Name:** Leo Bolaks
**StudentID:** C00299368

## Characteristics and blocks

| Characteristic | Blocks |
|----------------|--------|
| name  | empty, whitespace-only, single-char, normal |
| qty   | ≤ 0, 1..998, 999, **1000**, > 1000 |
| weight | ≤ 0, 1..99999, 100000, > 100000 |

## Fault-detection table

| Suite | Rows on correct SUT | Fails on faulty SUT? |
|-------|--------------------:|----------------------|
| EachChoice | (name="", qty=10, weight=500), (name="sword", qty=-1, weight=500), (name="sword", qty=500, weight=500), (name="sword", qty=500, weight=500), (name="sword", qty=2000, weight=500), (name="sword", qty=500, weight=200000), (name="     ", qty=500, weight=500), (name="sword", qty=500, weight=100000) |
| Pairwise   | (name="shield", qty=500, weight=50000), (name="shield", qty=10000, weight=200000), (name="shield", qty=-1, weight=-1), (name="   ", qty=500, weight=1000000), (name="", qty=500, weight=-1), (name="     ", qty=10000, weight=500), (name="", qty=-1, weight=500) |  |

## Report (150–250 words)

Which suite caught the fault, and why? If you were shipping this in a real project with limited time, which suite would you write?

inventory.cpp was used for these tests and was used due to having inclusive qty testing at equal to or over 1000, 
Each Choice tests can be checked no problem as there is only 1 problem that pops up at a time, whether it is empty name, negative quantity, quantity too large, or too heavy.

The only check that could not be done for Each Choice was duplicate, as in the function in inventory.cpp it checks against a key in a pool of items, because these tests are one off, we have no pool of items to work with, so it will always end up failing, A solution to that may be to change the input variable into the function to an Inventory type variable which allows multiple slots for names, weights and quantities, that way, if 2 exact same names are added, duplicate would actually return true and pass the test.

We cannot properly check Pairwise due to the function only returning 1 error. if the name is empty but also the weight is way too large, it would only return an error for the name being empty completely ignoring the weight being too large because of the order of checks inside of the function. So even if we do compare pairs together and have them be normal values, negative values, or positive values, they will still only be checked against the 1 error as it breaks out of the function the second an error is discoverd.

## Screenshots

* `screenshots/vscode.png`
* `screenshots/terminal.png`
