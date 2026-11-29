# CS 110 Assignment 2 — Contribution (Hooria Mansoor)

## Task 1 Comparison ("Hello", "Hellp", "hello")
Changing a single character ("Hello" to "Hellp") or changing letter case ("Hello" to "hello") alters the character codes processed inside `generateSeal()`, producing distinct 5-digit checksums while remaining deterministic for identical inputs and group seed.

## Task 4 Explanation (Chained Checksum Effect)
Each entry's seal is calculated from `date + text + to_string(prevSeal)`. Tampering with Entry 2 invalidates its seal, and because Entry 3 stores Entry 2's prior seal as `prevSeals[2]`, Entry 3's chain link breaks as well. Even if Entry 3's previous seal is updated to match Entry 2's new seal, Entry 3's stored seal still reflects the old chain value unless Entry 3 is also re-sealed—which then breaks Entry 4.

## Test Cases (T1–T4)
- **T1 (Add 4 entries, then Verify):** Add 4 valid entries and run Verify. Expected: All 4 entries pass seal and previous-seal checks. Actual: All entries verify cleanly.
- **T2 (Tamper with Entry 2 text, then Verify):** Modify Entry 2's text without updating its seal, then run Verify. Expected: Verification fails at Entry 2 due to seal mismatch. Actual: Entry 2 fails integrity check.
- **T3 (Tamper with Entry 2 and update its seal, then Verify):** Modify Entry 2's text and update its stored seal (and optionally update Entry 3's `prevSeal`), then run Verify. Expected: Verification fails at Entry 3 because its stored seal was derived from the previous chain value. Actual: Entry 3 fails integrity check.
- **T4 (Add 11th entry to full diary & invalid menu/index input):** Attempt to add an 11th entry after reaching 10 entries, and enter out-of-range/non-numeric choices. Expected: Full diary is rejected and invalid inputs are safely re-prompted. Actual: Entry rejected when full; invalid inputs handled without crashing.
