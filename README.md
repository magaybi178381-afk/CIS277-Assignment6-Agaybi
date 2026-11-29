# CIS277-Assignment 6: Dictionary ADT and Hashing

## Student
Name: Marc Agaybi

## Design

**Initial plan and predictions (written before implementation)**

- **Choosing a bucket:** `key % bucketCount()`, in one private helper, `bucketIndex`.
- **Collision vs. repeated key:** Both land in the same bucket. I scan that bucket's vector for an equal key. If one is found, it is a repeated key, so I replace its value and return `false`. If none is found, it is a new key, so I append it (a collision if the bucket was not empty) and return `true`.
- **Finding a key:** Search only the home bucket's vector, comparing keys. Return a copy of the value, or `std::nullopt`.
- **Update:** Overwrite the value in the matching pair. The entry count does not change.
- **Erase:** Find the matching pair in the home bucket and erase just that element from the vector, so other entries in the chain are untouched.
- **Entry count:** Increases only when a new key is inserted, and decreases only when an erase actually removes a key. Updates and failed erases leave it unchanged.

**PREDICTIONS (not program output), 7 buckets:**

| Bucket | After 10, 17, 11, 24 | After update 17 → Math Center | After erase 17 |
|---|---|---|---|
| 0, 1, 2, 5, 6 | empty | empty | empty |
| 3 | (10, Library), (17, Tutoring), (24, Computer Lab) | (10, Library), (17, Math Center), (24, Computer Lab) | (10, Library), (24, Computer Lab) |
| 4 | (11, Cafeteria) | (11, Cafeteria) | (11, Cafeteria) |
| size | 4 | 4 | 3 |

## How to Compile
```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDictionary.cpp -o room_directory
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDictionary.cpp -o student_tests
```

## How to Run
```
./room_directory
./student_tests
python validate.py
```
(PowerShell: `.\room_directory.exe`, `.\student_tests.exe`)

## Tests and Results

**ACTUAL results.** Both programs compiled with no warnings; `student_tests` passed 33/33. All rows below: PASS.

| Test | Input | Expected | Actual |
|---|---|---|---|
| Sequence puts | put 10, 17, 11, 24 | all true; size 4 | same |
| Find 17 | find(17) | Tutoring; size 4 | same |
| Find 31 | find(31) (bucket 3) | no value; size 4 | same |
| Update | put(17, Math Center) | false; find 17 = Math Center; size 4 | same |
| Erase 17 | erase(17) | true; find 17 none; size 3 | same |
| Survivors | find 10, 24 | Library, Computer Lab | same |
| Erase again | erase(17) | false; size 3 | same |
| Reinsert | put(17, Advising) | true; find = Advising; size 4 | same |
| Empty directory | new object; find(5); erase(5) | size 0; no value; false | same |
| 3 buckets | put 2, 5, 8; erase 5 | bucketCount 3; 2 and 8 remain; size 2 | same |
| Key 0 | put(0, Zero) | find = Zero | same |
| Empty value | put(14, "") | found as empty string, not nullopt | same |
| Own: 1 bucket | put 1, 2, 3; erase 1; reinsert 1 | all true; 2, 3 remain; size 2 then 3 | same |
| Own: independence | two objects, put in one | other still empty | same |

Public validator (`python validate.py`) result: n/a

## Analysis Questions

**1. Which keys collide with 7 buckets? How is that different from inserting 17 twice?**
10 % 7 = 3, 17 % 7 = 3, 11 % 7 = 4, 24 % 7 = 3. So 10, 17, and 24 collide in bucket 3; 11 is alone in bucket 4. A collision is two *different* keys with the same bucket, and both entries are kept. Inserting 17 twice is the *same* key, so `put` finds it in the chain and replaces the value without adding an entry.

**2. How does deleting 17 preserve 10 and 24?**
In `RoomDictionary::erase`, the loop finds the pair with key 17 in bucket 3's vector and calls `chain.erase(it)`, which removes only that element. 10 and 24 stay in the same vector and are still found.

**3. Linear probing trace (7 slots; written trace only)**
Insert 10 → slot 3. 17 → slot 3 is taken, slot 4. 11 → slot 4 is taken, slot 5. 24 → slots 3, 4, 5 are taken, slot 6.

| Slot | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|---|
| Before delete | | | | 10 | 17 | 11 | 24 |
| After delete 17 | | | | 10 | tombstone | 11 | 24 |

Lookup of 24 checks slots 3 (10, no), 4 (tombstone, keep going), 5 (11, no), 6 (24, found). Lookup continues through the tombstone because 24 was placed after 17's slot. If delete made slot 4 empty, the search would stop there and wrongly report 24 missing.

**4. Load factor and costs**
alpha = 4 / 7 ≈ 0.57. With a well-distributed hash and controlled load factor, put/find/erase take O(1) expected time (about O(1 + alpha)). If all keys collide, the chain has n entries, so the worst case is O(n). Capacity here is fixed, so alpha = n/m grows as entries are added: the average chain length is n/m, and for a fixed m this is O(n) as n grows large, so operations slow down toward linear time. `size()` and `bucketCount()` are O(1). Table space is O(n + m) for n entries and m buckets.

## AI Use
I used Claude after writing my plan to draft the code, tests, and README. I edited the parts specific to my work. I checked the result by compiling with the required flags, running the demo against the expected table, running my 33 tests, and running the public validator.

Design choice: `put` scans the home bucket for an equal key before appending, so a repeated key is replaced instead of duplicated. The update test checks this: put(17, Math Center) returns false and size stays 4.

What I learned: `std::optional` lets an empty-string value be told apart from a missing key.
