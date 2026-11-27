#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

const int MAX = 10;

// Helper: Set terminal text color/style via ANSI escape codes
// Common codes: "0" = reset, "1;36" = bold cyan, "1;32" = bold green,
// "1;33" = bold yellow, "5;31" = blinking red
void setColor(const string& code) {
    cout << "\033[" << code << "m";
}

// Task 1: Seal Function
unsigned int generateSeal(string text, unsigned int seed) {
    unsigned int seal = seed;

    for (int i = 0; i < (int)text.length(); i++) {
        seal = (((seal * 31) ^ (text[i] + i)) + seed) % 100000;
    }
    return seal;
}

// Task 2a: Add Entry Function
void addEntry(string dates[], string texts[], unsigned int seals[], unsigned int prevSeals[], int& count, unsigned int seed) {
    if (count >= MAX) {
        setColor("1;33");
        cout << "Diary is full! Cannot add more entries.\n";
        setColor("0");
        return;
    }

    string date, text;
    cout << "Enter date: ";
    getline(cin >> ws, date);
    cout << "Enter entry text: ";
    getline(cin, text);

    unsigned int prevSeal = (count == 0) ? 0 : seals[count - 1];
    unsigned int seal = generateSeal(date + text + to_string(prevSeal), seed);

    dates[count] = date;
    texts[count] = text;
    prevSeals[count] = prevSeal;
    seals[count] = seal;
    count++;

    setColor("1;32");
    cout << "Entry added successfully!\n";
    setColor("0");
}

// Task 2b: Display All Entries Function
void displayAll(const string dates[], const string texts[], const unsigned int seals[], const unsigned int prevSeals[], int count) {
    if (count == 0) {
        setColor("1;33");
        cout << "No diary entries found.\n";
        setColor("0");
        return;
    }

    setColor("1;36");
    cout << "\n--- Sealed Diary Entries (" << count << ") ---\n";
    setColor("0");

    for (int i = 0; i < count; i++) {
        cout << "Entry #" << (i + 1) << " [Index " << i << "]\n";
        cout << "  Date:      " << dates[i] << "\n";
        cout << "  Text:      " << texts[i] << "\n";
        cout << "  Prev Seal: " << prevSeals[i] << "\n";
        cout << "  Seal:      " << seals[i] << "\n";
    }
}

// Task 3: Verify Diary Function
bool verifyDiary(const string dates[], const string texts[], const unsigned int seals[], const unsigned int prevSeals[], int count, unsigned int seed) {
    // TODO: For each entry, check:
    //   (a) seal recomputes correctly from stored date, text, and prevSeal
    //   (b) for i > 0, prevSeals[i] == seals[i - 1] (and prevSeals[0] == 0)
    // TODO: On failure, print first bad entry number and which check failed in blinking red ("5;31"), then stop and return false
    // TODO: On success, print verified message in bold green ("1;32") and return true
    return true;
}

// Task 4: Tamper Helper
void tamperEntry(string dates[], string texts[], unsigned int seals[], unsigned int prevSeals[], int count, unsigned int seed) {
    // TODO: Validate index, overwrite text, and support testing T2 / T3 scenarios
    // TODO: Alert tampering action using blinking red ("5;31") and reset with setColor("0")
    // TODO: Include comment answering Task 4's question about entry 2, entry 3, and prevSeals[3]
}

int main() {
    // Parallel arrays for up to MAX = 10 entries
    string dates[MAX];
    string texts[MAX];
    unsigned int seals[MAX];
    unsigned int prevSeals[MAX];
    int count = 0;

    // Group seed = sum of last 4 digits of each team member's ID
    unsigned int seed = 6533 + 8618 + 9529; // 24680 (last 4 digits of CMS IDs: 586533, 588618, 589529)
    cout << "Hello: " << generateSeal("Hello", seed) << endl;
    cout << "Hellp: " << generateSeal("Hellp", seed) << endl;
    cout << "hello: " << generateSeal("hello", seed) << endl; // Print Task 1 test output for "Hello", "Hellp", and "hello"

    int choice;
    do {
        setColor("1;36");
        cout << "\n--- Sealed Diary Menu ---\n";
        setColor("0");

        cout << "1. Add Entry\n";
        cout << "2. Display All Entries\n";
        cout << "3. Verify Diary\n";
        cout << "4. Tamper Entry\n";
        cout << "5. Exit\n";

        setColor("1;33");
        cout << "Enter choice: ";
        setColor("0");
        cin >> choice;

        // TODO: Validate non-numeric input and clear newline before getline

        if (choice == 1) {
            addEntry(dates, texts, seals, prevSeals, count, seed);
        } else if (choice == 2) {
            displayAll(dates, texts, seals, prevSeals, count);
        } else if (choice == 3) {
            verifyDiary(dates, texts, seals, prevSeals, count, seed);
        } else if (choice == 4) {
            tamperEntry(dates, texts, seals, prevSeals, count, seed);
        } else if (choice == 5) {
            setColor("1;36");
            cout << "Exiting...\n";
            setColor("0");
        } else {
            setColor("5;31");
            cout << "Invalid menu option.\n";
            setColor("0");
        }

    } while (choice != 5);

    return 0;
}