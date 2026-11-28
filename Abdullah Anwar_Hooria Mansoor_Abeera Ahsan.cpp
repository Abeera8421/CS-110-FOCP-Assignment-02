#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX = 10;

struct Theme {
    string name;
    string welcomeTitle;
    string subtitle;
    string color;
    string border;
    string addLabel;
    string displayLabel;
    string verifyLabel;
    string tamperLabel;
    string exitLabel;
    string successMessage;
};

void setupThemes(Theme themes[]) {

   // Theme 1: Personal Diary
themes[0].name = "Personal Diary";
themes[0].welcomeTitle = "MY PERSONAL DIARY";
themes[0].subtitle = "Simple Thoughts. Lasting Memories.";
themes[0].color = "38;2;168;184;154"; // Sage Green
themes[0].border = ".";
themes[0].addLabel = "Add a New Entry";
themes[0].displayLabel = "View My Entries";
themes[0].verifyLabel = "Check Diary Integrity";
themes[0].tamperLabel = "Check for Alterations";
themes[0].exitLabel = "Close Diary";
themes[0].successMessage = "YOUR ENTRY HAS BEEN SAVED!";

    // Theme 2: Scholar's Journal
themes[1].name = "Scholar's Journal";
themes[1].welcomeTitle = "THE SCHOLAR'S JOURNAL";
themes[1].subtitle = "Knowledge Preserved Through Time";
themes[1].color = "38;2;198;161;91";  // Antique Gold
themes[1].border = "~";
themes[1].addLabel = "Record a New Observation";
themes[1].displayLabel = "Browse Ancient Notes";
themes[1].verifyLabel = "Authenticate Manuscripts";
themes[1].tamperLabel = "Investigate Altered Pages";
themes[1].exitLabel = "Close the Journal";
themes[1].successMessage = "YOUR OBSERVATIONS HAVE BEEN PRESERVED!";

    // Theme 3: Royal Chronicle
themes[2].name = "Royal Chronicle";
themes[2].welcomeTitle = "THE ROYAL CHRONICLES";
themes[2].subtitle = "Records of the Kingdom";
themes[2].color = "38;2;181;138;217"; // Royal Purple
themes[2].border = "=";
themes[2].addLabel = "Write a Royal Decree";
themes[2].displayLabel = "Read the Chronicles";
themes[2].verifyLabel = "Inspect Royal Records";
themes[2].tamperLabel = "Investigate Alterations";
themes[2].exitLabel = "Return to Kingdom";
themes[2].successMessage = "YOUR DECREE HAS BEEN PRESERVED!";

    // Theme 4: Classified Detective Files
themes[3].name = "Classified Detective Files";
themes[3].welcomeTitle = "TOP SECRET CASE FILES";
themes[3].subtitle = "Every Clue Leaves a Trace";
themes[3].color = "38;2;167;176;184"; // Steel Silver
themes[3].border = "#";
themes[3].addLabel = "Open a New Case";
themes[3].displayLabel = "Access Classified Files";
themes[3].verifyLabel = "Examine Evidence";
themes[3].tamperLabel = "Investigate Alterations";
themes[3].exitLabel = "Close Investigation";
themes[3].successMessage = "CASE FILE SUCCESSFULLY CREATED!";

   // Theme 5: Galactic Cyber Terminal
themes[4].name = "Galactic Cyber Terminal";
themes[4].welcomeTitle = "GALACTIC CYBER TERMINAL";
themes[4].subtitle = "SYSTEM ONLINE - BEYOND THE STARS";
themes[4].color = "38;2;69;214;232";  // Electric Cyan
themes[4].border = "*";
themes[4].addLabel = "Record a New Mission";
themes[4].displayLabel = "Access Mission Records";
themes[4].verifyLabel = "Run System Diagnostics";
themes[4].tamperLabel = "Detect Data Intrusion";
themes[4].exitLabel = "Disconnect System";
themes[4].successMessage = "MISSION DATA SUCCESSFULLY RECORDED!";

    // Theme 6: Miraculous Hero Journal
themes[5].name = "Miraculous Hero Journal";
themes[5].welcomeTitle = "MIRACULOUS HERO JOURNAL";
themes[5].subtitle = "A Secret Identity Diary";
themes[5].color = "38;2;229;57;69";   // Ladybug Red
themes[5].border = "o";
themes[5].addLabel = "Write a New Secret";
themes[5].displayLabel = "Revisit Memories";
themes[5].verifyLabel = "Check Journal Integrity";
themes[5].tamperLabel = "Test for Tampering";
themes[5].exitLabel = "Return to Civilian Mode";
themes[5].successMessage = "TIKKI, SPOTS ON!";

}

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

bool isValidDate(const string& date) {

    // Check the DD/MM/YYYY format
    if (date.length() != 10 || date[2] != '/' || date[5] != '/') {
        return false;
    }

    // Check that all other characters are digits
    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5) {
            if (date[i] < '0' || date[i] > '9') {
                return false;
            }
        }
    }

    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    if (year < 1 || month < 1 || month > 12) {
        return false;
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Account for leap years
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)) {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1]) {
        return false;
    }

    return true;
}

// Task 2a: Add Entry Function
void addEntry(string dates[], string texts[], unsigned int seals[], unsigned int prevSeals[], int& count, unsigned int seed, const Theme& theme) {
    if (count >= MAX) {
        setColor("1;33");
        cout << "Diary is full! Cannot add more entries.\n";
        setColor("0");
        return;
    }

    string date, text;
    cout << theme.addLabel << endl;
    cout << "Enter date (DD/MM/YYYY): ";
    getline(cin >> ws, date);

while (!isValidDate(date)) {
    setColor("5;31");
    cout << "Invalid date! Please enter a valid date (DD/MM/YYYY): ";
    setColor("0");
    getline(cin, date);
}
    cout << "Enter entry text: ";
    getline(cin, text);

    unsigned int prevSeal = (count == 0) ? 0 : seals[count - 1];
    unsigned int seal = generateSeal(date + text + to_string(prevSeal), seed);

    dates[count] = date;
    texts[count] = text;
    prevSeals[count] = prevSeal;
    seals[count] = seal;
    count++;

    cout << "\n";
    setColor("1;32");
    cout << theme.successMessage << endl;
    setColor("0");
    cout << "\n";
}

// Task 2b: Display All Entries Function
void displayAll(const string dates[], const string texts[], const unsigned int seals[], const unsigned int prevSeals[], int count, const Theme& theme) {
    if (count == 0) {
      setColor("1;" + theme.color);
      cout << "\n--- " << theme.displayLabel << " (" << count << ") ---\n";
      setColor("0");
       return;
    }

    setColor("1;36");
    cout << "\n--- " << theme.displayLabel << " (" << count << ") ---\n";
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

    if (count == 0) {
        cout << "There are no entries to tamper with.\n";
        return;
    }

    int index;

    cout << "Enter the entry index to tamper with (0 to " << count - 1 << "): ";
    cin >> index;

    while (index < 0 || index >= count) {
        setColor("5;31");
        cout << "Invalid index! Please enter a valid index: ";
        setColor("0");
        cin >> index;
    }

    cin.ignore();

    cout << "Enter the replacement text: ";
    getline(cin, texts[index]);

    setColor("5;31");
    cout << "\nWARNING: ENTRY HAS BEEN TAMPERED WITH!\n";
    setColor("0");

    // The original seal is deliberately NOT recalculated.
    // This allows verifyDiary() to detect the alteration.
}

int main() {
    Theme themes[6];
    setupThemes(themes);

    // Group seed = sum of last 4 digits of each team member's ID
    unsigned int seed = 6533 + 8618 + 9529;

    // Task 1: Seal Demonstration
    int themeChoice;

    setColor("38;2;242;230;162");

    cout << "\n";
    cout << "  +==========================================+\n";
    cout << "  |          TASK 1: SEAL DEMONSTRATION      |\n";
    cout << "  +==========================================+\n";
    cout << "  |                        |                 |\n";
    cout << "  |   TEXT                 |      SEAL       |\n";
    cout << "  |------------------------+-----------------|\n";

    setColor("0");

    cout << "  |   " << left << setw(21) << "Hello"
         << "|   " << right << setw(10) << generateSeal("Hello", seed) << "    |\n";

    cout << "  |   " << left << setw(21) << "Hellp"
         << "|   " << right << setw(10) << generateSeal("Hellp", seed) << "    |\n";

    cout << "  |   " << left << setw(21) << "hello"
         << "|   " << right << setw(10) << generateSeal("hello", seed) << "    |\n";

    setColor("38;2;242;230;162");
    cout << "  +==========================================+\n";

    setColor("0");
    cout << "\n";

    // Choose diary theme
    setColor("38;2;242;230;162");

    cout << "  *==========================================*\n";
    cout << "  |                                          |\n";
    cout << "  |          CHOOSE YOUR DIARY THEME         |\n";
    cout << "  |                                          |\n";
    cout << "  *==========================================*\n";

    setColor("0");

    for (int i = 0; i < 6; i++) {
        cout << "     " << i + 1 << ". " << themes[i].name << endl;
    }

    setColor("38;2;232;168;184");
    cout << "\n     Enter your theme choice (1-6): ";
    setColor("0");
    cin >> themeChoice;

    while (themeChoice < 1 || themeChoice > 6) {
        cout << "Invalid choice! Please select 1-6: ";
        cin >> themeChoice;
    }

    int currentTheme = themeChoice - 1;

    setColor(themes[currentTheme].color);

    cout << "\n===========================================\n";
    cout << "       " << themes[currentTheme].welcomeTitle << endl;
    cout << "       " << themes[currentTheme].subtitle << endl;
    cout << "===========================================\n";

    setColor("0");

    // Parallel arrays for up to MAX = 10 entries
    string dates[MAX];
    string texts[MAX];
    unsigned int seals[MAX];
    unsigned int prevSeals[MAX];
    int count = 0;

    int choice;

    do {
        if (currentTheme == 5) {
            setColor("38;2;229;57;69");
        }
        else {
            setColor(themes[currentTheme].color);
        }

        // Print decorative border
        for (int i = 0; i < 40; i++) {
            cout << themes[currentTheme].border;
        }

        cout << "\n";
        cout << "       " << themes[currentTheme].name << endl;

        // Print decorative border again
        for (int i = 0; i < 40; i++) {
            cout << themes[currentTheme].border;
        }

        cout << "\n";

        setColor("0");

        if (currentTheme == 5) {

            setColor("38;2;229;57;69");
            cout << "1. " << themes[currentTheme].addLabel << endl;

            setColor("97");
            cout << "2. " << themes[currentTheme].displayLabel << endl;

            setColor("38;2;229;57;69");
            cout << "3. " << themes[currentTheme].verifyLabel << endl;

            setColor("97");
            cout << "4. " << themes[currentTheme].tamperLabel << endl;

            setColor("38;2;229;57;69");
            cout << "5. " << themes[currentTheme].exitLabel << endl;

            setColor("97");
            cout << "6. Exit Program" << endl;

            setColor("0");

        } else {

            cout << "1. " << themes[currentTheme].addLabel << endl;
            cout << "2. " << themes[currentTheme].displayLabel << endl;
            cout << "3. " << themes[currentTheme].verifyLabel << endl;
            cout << "4. " << themes[currentTheme].tamperLabel << endl;
            cout << "5. " << themes[currentTheme].exitLabel << endl;
            cout << "6. Exit Program" << endl;
        }

        cout << endl;
        setColor("38;2;232;168;184");
        cout << "Enter choice: ";
        setColor("0");
        cin >> choice;

        // TODO: Validate non-numeric input and clear newline before getline

        if (choice == 1) {
            addEntry(dates, texts, seals, prevSeals, count, seed, themes[currentTheme]);

        } else if (choice == 2) {
            displayAll(dates, texts, seals, prevSeals, count, themes[currentTheme]);

        } else if (choice == 3) {
            cout << "Verification feature is under development.\n";

        } else if (choice == 4) {
            cout << "Tampering feature is under development.\n";

        } else if (choice == 5) {

            int newThemeChoice;

            setColor("38;2;242;230;162");

            cout << "\n";
            cout << "  *==========================================*\n";
            cout << "  |                                          |\n";
            cout << "  |          CHOOSE YOUR DIARY THEME         |\n";
            cout << "  |                                          |\n";
            cout << "  *==========================================*\n";

            setColor("0");

            for (int i = 0; i < 6; i++) {
                cout << "     " << i + 1 << ". " << themes[i].name << endl;
            }

            setColor("38;2;232;168;184");
            cout << "\n     Enter your theme choice (1-6): ";
            setColor("0");

            cin >> newThemeChoice;

            while (newThemeChoice < 1 || newThemeChoice > 6) {
                cout << "Invalid choice! Please select 1-6: ";
                cin >> newThemeChoice;
            }

            currentTheme = newThemeChoice - 1;

            setColor(themes[currentTheme].color);

            cout << "\n===========================================\n";
            cout << "       " << themes[currentTheme].welcomeTitle << endl;
            cout << "       " << themes[currentTheme].subtitle << endl;
            cout << "====================================\n";

            setColor("0");

        } else if (choice == 6) {

            setColor("1;36");
            cout << "Exiting the program...\n";
            setColor("0");

        } else {
            setColor("5;31");
            cout << "Invalid menu option.\n";
            setColor("0");
        }

    } while (choice != 6);

    return 0;
}
