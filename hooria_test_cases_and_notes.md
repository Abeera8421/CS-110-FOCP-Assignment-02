# CS 110 Assignment 2 — Contribution (Hooria Mansoor)

## Task 1 Comparison ("Hello", "Hellp", "hello")
Changing a single character ("Hello" to "Hellp") or changing letter case ("Hello" to "hello") changes the character values processed by `generateSeal()`, producing different checksum values. Using the group seed (24680), the calculated seals are 33078 for "Hello", 33073 for "Hellp", and 1846 for "hello". The function is deterministic because the same input and seed always produce the same result. A different seed changes the calculated output because the seed is incorporated into the seal-generation formula.

## Task 4 Explanation (Chained Checksum Effect)
Each entry's seal is calculated using `date + text + to_string(prevSeal)`. If Entry 2 is edited without updating its stored seal, its checksum becomes invalid, so verification stops at Entry 2. If Entry 2 is re-sealed, its checksum becomes valid, but Entry 3's previous-seal link becomes incorrect because it still contains Entry 2's old seal. Updating Entry 3's previous-seal link to match Entry 2's new seal makes the link valid, but Entry 3's stored checksum then becomes incorrect because it was originally calculated using the old previous seal. Re-sealing Entry 3 would similarly affect Entry 4's previous-seal link. This demonstrates how changing an earlier entry can affect the integrity of subsequent entries in the chain.

*Array Indexing Note:* The assignment refers to `prevSeals[3]` when discussing the next entry's previous seal. However, this program uses zero-based array indexing. Entry 3 is stored at index 2, so its previous-seal value is `prevSeals[2]`. The program's `updateNextPreviousSeal()` function updates this value when Entry 2 is selected.

## Test Cases (T1–T4)
- *T1 (Add 4 entries, then Verify):*
  *Input:* Add four valid diary entries with valid dates and non-empty text, then select Verify.
  *Expected:* All four entries pass their checksum and previous-seal link checks.
  *Actual:* All four entries verified successfully, and the program displayed "DIARY VERIFIED SUCCESSFULLY!"

- *T2 (Tamper with the text of Entry 2, then Verify):*
  *Input:* Change Entry 2's text, choose "no" when asked to update its stored seal, and run Verify.
  *Expected:* Verification stops at Entry 2 because its calculated seal does not match its stored seal.
  *Actual:* Verification stopped at Entry 2 and reported an incorrect seal.

- *T3 (Tamper with Entry 2 and re-seal only that entry, then Verify):*
  *Input:* Change Entry 2's text, choose "yes" to update its stored seal, then choose "no" when asked to update Entry 3's previous-seal link. Run Verify.
  *Expected:* Entries 1 and 2 pass verification, but verification stops at Entry 3 because its previous-seal link does not match Entry 2's updated seal.
  *Actual:* Entries 1 and 2 verified successfully. Entry 3 failed the previous-seal link check, and verification stopped there.

- *T4 (Add an 11th entry to a full diary and enter invalid menu/index input):*
  *Input:* Add ten entries, attempt to add an eleventh entry, and enter an invalid menu choice or an out-of-range entry index.
  *Expected:* The program rejects the eleventh entry because the diary is full and safely re-prompts for invalid menu choices or indexes.
  *Actual:* The eleventh entry was rejected with a full-diary message. Invalid menu choices and out-of-range indexes were rejected, and the program re-prompted without crashing.
