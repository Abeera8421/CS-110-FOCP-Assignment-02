# The Sealed Diary
### Assignment 2 — Detecting Tampering with Chained Checksums

**Course:** CS110 — Fundamentals of Computer Programming  
**Class:** BESE-17A  
**Instructor:** Dr. Momina Moetesum  
**Lab Engineer:** Ms. Sundus Dawood  
**Programming Language:** C++  
**GitHub Repository:** [(https://github.com/Abeera8421/CS-110-FOCP-Assignment-02)]

---

## 1. Project Overview

The Sealed Diary is a beginner-level C++ console application that stores diary entries and uses chained checksums to detect unauthorised changes.

Each entry contains a date, written text, a checksum (seal), and the previous entry's seal. This creates a chain in which changing an entry can cause its checksum or the links between entries to become invalid.

The project demonstrates how checksums and chained verification can help identify tampering in stored information.

## 2. Project Objectives

- Create and manage diary entries.
- Generate a unique checksum for each entry using a simple algorithm.
- Link entries through previous-seal values.
- Detect changes to entry contents.
- Identify broken links in the checksum chain.
- Demonstrate how tampering with one entry can affect subsequent entries.

## 3. Features

- **Add Entry:** Create a diary entry with a date and written content.
- **Display Entries:** View saved entries, their seals, previous seals, and verification warnings.
- **Verify Diary:** Check every entry's checksum and its connection to the previous entry.
- **Tamper with Entry:** Modify the text of an existing entry and choose whether to update its stored seal.
- **Update Next Previous Seal:** Update the next entry's previous-seal reference to match the selected entry's seal.
- **Show Seal Calculation:** Display the checksum calculation for an entry.
- **Six Diary Themes:** Choose from six different visual themes.
- **Input Validation:** Validate dates, menu choices, and entry selections.
- **Entry Limit:** Store a maximum of 10 entries.

## 4. Technologies and Concepts Used

- C++ programming language
- Functions and structures
- Fixed-size arrays
- Strings
- Loops and conditional statements
- Input validation
- User-defined functions
- Bitwise XOR operation
- Checksum generation
- Chained checksum verification
- ANSI escape codes for coloured console output
- ASCII art for the diary interface

## 5. Project Structure

```text
The-Sealed-Diary/
│
├── main.cpp       # Complete C++ source code
└── README.md      # Project documentation
```

## 6. Requirements

- A C++ compiler supporting C++11 or later.
- A terminal or command-line interface.
- A code editor or IDE, such as Visual Studio Code.

## 7. Compilation and Execution

**Compile the program:**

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

## 8. Main Menu

The program provides the following menu options:

| Option | Function |
|---|---|
| 1 | Add a new diary entry |
| 2 | Display all diary entries |
| 3 | Verify diary integrity |
| 4 | Tamper with an entry |
| 5 | Update the next previous-seal reference |
| 6 | Show seal calculation |
| 7 | Exit the program |

## 9. Program Functions

The program is organised into 14 main functions:

| Function | Purpose |
|---|---|
| `setupThemes()` | Initialises the six diary themes and their display settings. |
| `setColor()` | Applies ANSI colours to console output. |
| `isValidDate()` | Checks date format, valid days, months, and leap years. |
| `generateSeal()` | Generates a checksum using the character-based algorithm. |
| `addEntry()` | Accepts and stores a new diary entry and its seal. |
| `displayAll()` | Displays diary entries, seal information, and warnings. |
| `verifyDiary()` | Checks every entry's checksum and previous-seal link. |
| `tamperEntry()` | Modifies the text of a selected entry and handles its stored seal. |
| `updateNextPreviousSeal()` | Updates the next entry's previous-seal reference. |
| `showSealCalculation()` | Displays the steps involved in generating an entry's seal. |
| `getMenuChoice()` | Gets and validates the user's menu selection. |
| `chooseTheme()` | Allows the user to select a diary theme. |
| `showThemeScene()` | Displays the selected theme's introductory scene. |
| `main()` | Controls the program flow and connects the functions. |

## 10. Chained Checksum Mechanism

The project uses a simple checksum algorithm to generate a seal for each diary entry.

### Group Seed

The seed is calculated using the group members' student ID digits:

```cpp
unsigned int seed = 6533 + 8618 + 9529;
```

Therefore:

\[
\boxed{\text{Seed} = 24680}
\]

### Checksum Formula

The `generateSeal()` function uses the following recurrence formula.

**Initial Value:**

\[
\boxed{S_0 = \text{Seed} = 24680}
\]

**Seal Generation:**

\[
\boxed{
S_{i+1}
=
\left(
\left[
(S_i \times 31)
\oplus
(C_i+i)
\right]
+\text{Seed}
\right)
\bmod 100000
}
\]

**Where:**

- \(S_i\) = Current seal value.
- \(S_{i+1}\) = Updated seal value.
- \(C_i\) = Character value at position \(i\).
- \(i\) = Character position, starting from 0.
- \(\oplus\) = Bitwise XOR operation.
- `Seed` = 24680.

**Exact C++ Implementation:**

```cpp
unsigned int generateSeal(string text, unsigned int seed) {
    unsigned int seal = seed;
    for (int i = 0; i < (int)text.length(); i++) {
        seal = (((seal * 31) ^ (text[i] + i)) + seed) % 100000;
    }
    return seal;
}
```

### How the Chain Works

Each entry's checksum is generated using:

```cpp
date + text + to_string(prevSeal)
```

- The first entry uses `0` as its previous seal.
- Every subsequent entry uses the preceding entry's seal.
- Each entry therefore depends on its own contents and the previous entry's seal.

This creates a chain of linked checksums.

## 11. Tampering Detection and Verification

The `verifyDiary()` function checks every stored entry.

It performs two checks:

1. **Checksum Verification:** Recalculates the entry's seal and compares it with the stored seal.
2. **Previous-Seal Link Verification:** Checks whether the entry's previous-seal reference matches the preceding entry's stored seal.

The program continues checking all entries even if an earlier entry fails verification.

### What Happens When an Entry Is Modified?

- If the text is changed without updating its stored seal, its checksum will not match.
- If the modified entry is given a new seal, its own checksum can pass.
- However, the next entry may still contain the old previous-seal reference, causing its chain link to fail.
- Updating the next entry's previous-seal reference alone does not regenerate that entry's checksum or repair the remaining chain.

**Important:** Changing one entry can affect the integrity of later entries because their seals depend on the previous-seal values in the chain.

## 12. Diary Themes

The program includes six visual themes, each with its own colour scheme, labels, and presentation.

| Theme | Description |
|---|---|
| Personal Diary | A cosy and personal writing environment. |
| Scholar's Journal | A study-inspired journal for academic notes. |
| Royal Chronicle | A royal-themed journal with an elegant appearance. |
| Classified Detective Files | A secret case-file interface inspired by detective investigations. |
| Galactic Cyber Terminal | A futuristic interface with a cyber-inspired appearance. |
| Miraculous Hero Journal | A heroic journal with a bold, action-inspired design. |

Each theme provides a customised diary experience while retaining the same underlying checksum functionality.

## 13. Input Validation

The program includes input validation to reduce incorrect entries and invalid operations.

- **Date Validation:** Checks the `DD/MM/YYYY` format and validates calendar dates, including leap years.
- **Menu Validation:** Rejects invalid menu selections.
- **Entry Selection:** Checks that the selected entry number is within the available range.
- **Diary Capacity:** Prevents adding more than 10 entries.
- **Empty Diary:** Handles operations when no entries have been added.

## 14. Testing

The following tests were used to check the program's functionality and tampering detection.

| Test | Procedure | Expected Result |
|---|---|---|
| T1 | Add four entries and select Verify. | All four entries should pass verification. |
| T2 | Modify Entry 2's text without updating its stored seal, then Verify. | Entry 2 should report a checksum mismatch. |
| T3 | Modify Entry 2's text and update only its stored seal, then Verify. | Entry 2 should pass its checksum check, while Entry 3 should report a broken previous-seal link. |
| T4 | Fill the diary with 10 entries, attempt to add an 11th entry, and enter an invalid menu option or entry index. | The program should reject the extra entry and handle invalid input. |

### Additional Checksum Tests

The following sample calculations were used to check the checksum algorithm:

| Text | Seed | Generated Seal |
|---|---:|---:|
| `Hello` | 24680 | 33078 |
| `Hellp` | 24680 | 33073 |
| `hello` | 24680 | 1846 |

These examples demonstrate that changing the input text can produce a different checksum.

## 15. Limitations

- The program stores entries in fixed-size arrays.
- A maximum of 10 entries can be stored.
- Entries are not saved permanently and are lost when the program closes.
- The checksum algorithm is intended for educational demonstration, not real-world cryptographic security.
- ANSI colours may not display correctly in every terminal.
- The program does not provide password protection or encryption.

## 16. Future Improvements

- Add file handling to save and load diary entries.
- Increase or make the entry limit configurable.
- Add password protection.
- Introduce stronger cryptographic hash algorithms.
- Improve the interface and add more themes.
- Add options to edit, search, and delete entries.

## 17. Group Contributions

| Group Member | Student ID | Contributions |
|---|---:|---|
| Abdullah Anwar | 588618 | Developed menu options 5, 6, and 7; implemented the `displayAll()` function; added the 3rd and 4th themes; contributed to ASCII-art designs and overall interface presentation; verified and reviewed the complete code; prepared the README and project documentation/report. |
| Hooria Mansoor | 589529 | Prepared the Task 1 checksum comparison and Task 4 chained-checksum explanation; documented the expected results and test cases (T1–T4); contributed to assignment documentation and testing notes. |
| Abeera Ahsan | 586533 | Developed the core diary functionality, including entry creation, date validation, checksum generation, and chained-seal handling; implemented entry tampering and the next previous-seal update functionality; developed input validation and the theme-selection flow; designed the diary cover and customised visual presentation, including tampering warnings and entry displays; assisted with project documentation. |

## 18. AI Tool Usage and Acknowledgement

AI tools were used as assistance during the development of this project for understanding programming concepts, troubleshooting errors, reviewing code, improving comments, understanding the ANSI and ASCII codes and refining documentation.

The group reviewed and adapted the suggestions to the project's requirements and maintained responsibility for the final implementation and submission.

## 19. License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
