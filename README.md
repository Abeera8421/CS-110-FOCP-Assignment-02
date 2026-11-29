# The Sealed Diary

### Assignment 2 — Detecting Tampering with Chained Checksums

A secure digital record system that uses chained checksums to detect unauthorised modifications to diary entries.

---

## 1. Project Information

| Detail | Information |
|---|---|
| Course | CS110 — Fundamentals of Computer Programming |
| Class | BESE-17A |
| Assignment | Assignment 2 — The Sealed Diary |
| Instructor | Dr. Momina Moetesum |
| Lab Engineer | Ms. Sundus Dawood |
| Language | C++ |
| GitHub Repository |[  ](https://github.com/Abeera8421/CS-110-FOCP-Assignment-02.git)|

## 2. Project Overview

The Sealed Diary is a C++ application that stores diary entries and protects their integrity using **chained checksums**.

Each entry contains a date, text, previous seal, and its own generated seal. The seal is calculated using the entry's contents, a seed value, and the previous entry's seal. This creates a chain in which modifying an earlier entry can affect the integrity of subsequent entries.

The project demonstrates basic data integrity, checksum generation, input validation, arrays, structures, functions, and tampering detection.

## 3. Objectives

- Generate unique seals using a custom checksum algorithm.
- Connect diary entries through chained checksums.
- Detect modifications to stored entries.
- Verify the integrity of the diary.
- Demonstrate how tampering affects the checksum chain.
- Apply fundamental C++ programming concepts.

## 4. Features

- **Add Entries:** Store diary entries with validated dates and text.
- **Display Entries:** View all entries, their indices, contents, previous seals, and generated seals.
- **Verify Diary:** Recalculate seals and check the integrity of entries and their links.
- **Tamper with Entries:** Modify an existing entry to demonstrate tampering detection.
- **Reveal Seal Calculation:** Display the checksum calculation process.
- **Switch Themes:** Choose between six customised diary themes.
- **Input Validation:** Handle invalid dates, menu choices, and entry indices.

## 5. Technologies and Concepts

**Technology:** C++ (C++11 or later)

**Concepts used:**

- Variables, constants, and data types
- Arrays and structures
- Functions and function parameters
- Loops and conditional statements
- Strings and string operations
- Type conversion using `to_string()`
- Arithmetic and bitwise XOR (`^`)
- Input validation
- ANSI escape codes for coloured terminal output

## 6. Project Structure

```text
The-Sealed-Diary/
│
├── main.cpp       # Complete C++ source code
└── README.md      # Project documentation
```

## 7. Requirements and Installation

**Requirements:**

- A C++ compiler supporting C++11 or later.
- A terminal or command-line interface.

**Compilation:**

```bash
g++ -std=c++11 main.cpp -o sealed_diary
```

**Run on macOS/Linux:**

```bash
./sealed_diary
```

**Run on Windows:**

```bash
sealed_diary.exe
```

## 8. How to Use the Program

After launching the application, select a diary theme and use the main menu:

| Option | Function |
|---|---|
| 1 | Add a Diary Entry |
| 2 | Display All Entries |
| 3 | Verify Diary Integrity |
| 4 | Tamper with an Entry |
| 5 | Reveal Seal Calculation |
| 6 | Switch Diary Theme |
| 7 | Exit |

Follow the prompts to enter dates, diary text, and entry indices. The program validates user input before processing it.

## 9. Program Architecture

The program is organised into 14 user-defined functions:

| Function | Purpose |
|---|---|
| `setupThemes()` | Initialises the six diary themes. |
| `setColor()` | Applies ANSI terminal text colours. |
| `isValidDate()` | Checks date format, valid days, months, and leap years. |
| `generateSeal()` | Generates a checksum using text and a seed. |
| `addEntry()` | Stores an entry and generates its chained seal. |
| `displayAll()` | Displays entries and their checksum information. |
| `verifyDiary()` | Recalculates seals and checks chain integrity. |
| `tamperEntry()` | Modifies an existing entry for testing. |
| `updateNextPreviousSeal()` | Updates the next entry's previous-seal link. |
| `showSealCalculation()` | Displays the seal calculation process. |
| `getMenuChoice()` | Validates numeric menu input and its range. |
| `showThemeScene()` | Displays the selected theme's ASCII-art scene. |
| `chooseTheme()` | Allows the user to select a diary theme. |
| `main()` | Initialises the program and controls the main menu. |

The program uses arrays to store diary entries and their associated dates, seals, and previous seals. A `Theme` structure stores the information required to customise the interface.

## 10. Chained Checksum Mechanism

### Seed Value

The group seed is calculated as:

```cpp
unsigned int seed = 6533 + 8618 + 9529;
```

Therefore:

```text
Seed = 24680
```

### Seal Generation Algorithm

The `generateSeal()` function uses arithmetic operations and bitwise XOR to calculate a seal.

**Exact implementation:**

```cpp
unsigned int generateSeal(string text, unsigned int seed) {
    unsigned int seal = seed;
    for (int i = 0; i < (int)text.length(); i++) {
        seal = (((seal * 31) ^ (text[i] + i)) + seed) % 100000;
    }
    return seal;
}
```

The algorithm:

1. Initialises the seal with the seed.
2. Processes each character in the input string.
3. Multiplies the current seal by 31.
4. Applies XOR with the character value and its position.
5. Adds the seed and takes the remainder modulo 100000.
6. Returns the final seal.

The same input and seed produce the same seal. Changes in the input or seed can produce a different result.

### Chaining Entries

Every diary entry has its own seal. However, each entry after the first also uses the previous entry's seal.

The calculation input is:

```text
Date + Text + to_string(Previous Seal)
```

The chain works as follows:

| Entry | Previous Seal | Seal Calculation |
|---|---|---|
| Entry 1 | `0` | `generateSeal(Date1 + Text1 + "0", seed)` |
| Entry 2 | Seal 1 | `generateSeal(Date2 + Text2 + to_string(Seal1), seed)` |
| Entry 3 | Seal 2 | `generateSeal(Date3 + Text3 + to_string(Seal2), seed)` |

The first entry uses `0` as its previous seal because no earlier entry exists.

This dependency connects the entries and helps detect changes to earlier records.

## 11. Tampering Detection and Verification

The `verifyDiary()` function checks two things for every entry:

1. Whether its stored seal matches the newly calculated seal.
2. Whether its stored previous seal matches the preceding entry's seal.

If an entry is modified, its recalculated seal may differ from its stored seal. This indicates that the entry has been tampered with.

Because subsequent entries depend on earlier seals, changing an earlier entry can also affect the integrity of the chain.

**Important behaviour:**

- Verification stops at the first detected failure.
- Tampered entries are not automatically resealed, allowing verification to detect the mismatch.
- Updating the next entry's previous-seal link does not automatically regenerate its own seal.
- Resealing is only appropriate when intentionally making a legitimate change and restoring the chain, not when testing tampering detection.

The `tamperEntry()` function allows modifications to be demonstrated, while `updateNextPreviousSeal()` updates the next entry's stored link when requested.

## 12. Diary Themes

The program provides six customised themes, each with its own colours, labels, messages, and ASCII-art scene.

| No. | Theme | Design |
|---|---|---|
| 1 | Personal Diary | A cosy personal writing space. |
| 2 | Scholar's Journal | A study desk and academic setting. |
| 3 | Royal Chronicle | A royal palace and throne. |
| 4 | Classified Detective Files | A detective case room with evidence and clues. |
| 5 | Galactic Cyber Terminal | A futuristic interface with radar and system status. |
| 6 | Miraculous Hero Journal | A superhero headquarters and mission setting. |

Users can select a theme at the beginning or switch themes through the main menu.

## 13. Input Validation

The program includes validation to prevent invalid input from interrupting normal execution.

- **Dates:** Checks the `DD/MM/YYYY` format, valid calendar dates, and leap years.
- **Menu Choices:** Accepts valid numeric choices within the permitted range.
- **Entry Indices:** Rejects indices that do not correspond to existing entries.
- **Non-numeric Input:** Handles characters and strings entered where numbers are expected, preventing infinite input loops.
- **Diary Capacity:** Prevents adding entries beyond the available array capacity.

## 14. Testing and Results

The project includes the following assignment test cases:

### T1 — Basic Seal Generation

The program generates seals for three strings using the group seed `24680`.

| Input | Generated Seal |
|---|---:|
| `Hello` | 33078 |
| `Hellp` | 33073 |
| `hello` | 1846 |

**Observation:** Changes in characters or letter case produce different seals, demonstrating that the checksum depends on the input.

### T2 — Adding Multiple Entries

Multiple diary entries are added and their seals are generated using the previous entry's seal.

**Expected result:** Each entry stores its own seal and the correct previous-seal link, allowing the diary chain to be verified.

### T3 — Tampering Detection

An existing diary entry is modified after being stored.

**Expected result:** The recalculated seal differs from the stored seal, allowing the program to identify the modification and stop verification at the first failure.

### T4 — Previous-Seal Link Update

The previous-seal link of the next entry is updated after an earlier entry is resealed.

**Expected result:** The next entry's link is updated, but its own seal must also be recalculated because its checksum depends on that link. Subsequent entries must be recalculated in order to restore the chain.

### Additional Validation Tests

The program also checks:

- Invalid and out-of-range menu choices.
- Alphabetic input where numeric input is required.
- Invalid dates and leap-year cases.
- Non-existent entry indices.
- Attempts to add entries beyond the maximum capacity.

## 15. Limitations

- The diary uses a fixed-size array with a maximum capacity of 10 entries.
- Entries are stored in memory and are not preserved after the program exits.
- The checksum algorithm is custom-built for educational purposes and is not cryptographically secure.
- The program does not use encryption or password-based authentication.
- Verification stops at the first detected integrity failure.

## 16. Future Improvements

Possible enhancements include:

- File handling for permanent diary storage.
- Dynamic storage for an unlimited number of entries.
- Stronger cryptographic hash functions.
- Password protection and encryption.
- Automatic recalculation of subsequent seals after legitimate edits.
- Improved search and editing functionality.

## 17. AI Tool Usage and Transparency

AI tools were used as assistance during development for understanding programming concepts, troubleshooting errors, reviewing code, and improving documentation.

The project implementation, testing, and final code should be reviewed and understood by the student to ensure familiarity with the concepts and functionality used.

## 18. Acknowledgements

This project was completed as part of the Fundamentals of Computer Programming coursework.

Thanks to the course instructor and lab engineer for their guidance and support throughout the assignment.

## 19. License

This project is licensed under the MIT License — see the [LICENSE](https://github.com/Abeera8421/FOCP-OEL-8/blob/main/LICENSE) file for details.
