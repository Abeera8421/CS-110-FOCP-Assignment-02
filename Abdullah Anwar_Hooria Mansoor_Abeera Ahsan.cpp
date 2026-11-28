
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX = 10;
const string RESET = "\033[0m";
// Stores the information and menu labels for each diary theme.
struct Theme
{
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
// 1. SET UP THE SIX DIARY THEMES
void setupThemes(Theme themes[])
{

    themes[0] = {
        "Personal Diary", "MY PERSONAL DIARY", "A place for my thoughts",
        "38;2;168;184;154", "==========================================",
        "Add a New Entry", "View My Entries", "Check Diary Integrity",
        "Alter a Diary Entry", "Close Diary", "Entry added successfully!"};
    themes[1] = {
        "Scholar's Journal", "SCHOLAR'S JOURNAL", "Knowledge and observations",
        "38;2;198;161;91", "==========================================",
        "Record a New Observation", "Browse Ancient Notes",
        "Authenticate Manuscripts", "Revise a Journal Record",
        "Close the Journal", "Observation recorded successfully!"};
    themes[2] = {
        "Royal Chronicle", "THE ROYAL CHRONICLE", "Records of the Kingdom",
        "38;2;181;138;217", "==========================================",
        "Write a Royal Decree", "Read the Chronicles",
        "Inspect Royal Records", "Alter a Royal Decree",
        "Return to Kingdom", "Royal decree recorded successfully!"};
    themes[3] = {
        "Classified Detective Files", "CLASSIFIED FILES",
        "Confidential Investigation Records",
        "38;2;167;176;184", "==========================================",
        "Open a New Case", "Access Classified Files",
        "Examine Evidence", "Modify a Case File",
        "Close Investigation", "Case file added successfully!"};
    themes[4] = {
        "Galactic Cyber Terminal", "GALACTIC CYBER TERMINAL",
        "Mission Control System",
        "38;2;69;214;232", "==========================================",
        "Record a New Mission", "Access Mission Records",
        "Run System Diagnostics", "Corrupt Mission Data",
        "Disconnect System", "Mission recorded successfully!"};
    themes[5] = {
        "Miraculous Hero Journal", "HERO'S SECRET JOURNAL",
        "Keeping secrets safe",
        "38;2;229;57;69", "==========================================",
        "Write a New Secret", "Revisit Memories",
        "Check Journal Integrity", "Alter a Hero's Record",
        "Return to Civilian Mode", "Secret recorded successfully!"};
}
// 2. CHANGE TEXT COLOUR
void setColor(const string &code)
{
    cout << "\033[" << code << "m";
}
// 3. GENERATE THE SEAL
// Generates a seal using the text and the group's seed. The same text and seed always produce the same seal.
unsigned int generateSeal(string text, unsigned int seed)
{
    unsigned int seal = seed;

    for (int i = 0; i < (int)text.length(); i++)
    {
        seal = (((seal * 31) ^ (text[i] + i)) + seed) % 100000;
    }
    return seal;
}
// 4. VALIDATE THE DATE
// Checks the date format and makes sure the date exists.
bool isValidDate(string date)
{
    if (date.length() != 10 || date[2] != '/' || date[5] != '/')
    {
        return false;
    }
    // Check that the date contains numbers in the correct places.
    for (int i = 0; i < 10; i++)
    {
        if (i != 2 && i != 5 && (date[i] < '0' || date[i] > '9'))
        {
            return false;
        }
    }
    int day = stoi(date.substr(0, 2)), month = stoi(date.substr(3, 2)), year = stoi(date.substr(6, 4));

    if (year < 1 || month < 1 || month > 12)
    {
        return false;
    }
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    // February has 29 days in a leap year.
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
    {
        daysInMonth[1] = 29;
    }
    if (day < 1 || day > daysInMonth[month - 1])
    {
        return false;
    }
    return true;
}

int chooseTheme(const Theme themes[])
{
    cout << "\n========== CHOOSE YOUR DIARY THEME ==========\n";
    for (int i = 0; i < 6; i++)
    {
        cout << i + 1 << ". " << themes[i].name << endl;
    }
    cout << "\nEnter your choice: ";
    int choice = getMenuChoice(1, 6) - 1;
    showThemeScene(choice, themes);
    return choice;
}

// 5. ADD A NEW ENTRY
void addEntry(
    string dates[], string texts[], string originalTexts[],
    unsigned int seals[], unsigned int prevSeals[],
    int &count, unsigned int seed, const Theme &theme)
{
    // Do not allow more than MAX entries.
    if (count >= MAX)
    {
        setColor("1;33");
        cout << "Diary is full! Cannot add more entries.\n"
             << RESET;
        return;
    }
    string date, text;
    cout << theme.addLabel << endl;
    // Ask for a valid date.
    cout << "Enter date (DD/MM/YYYY): ";
    getline(cin, date);

    while (!isValidDate(date))
    {
        setColor("5;31");
        cout << "Invalid date! Please enter a valid date (DD/MM/YYYY): " << RESET;
        getline(cin, date);
    }
    // Do not allow an empty diary entry.
    cout << "Enter entry text: ";
    getline(cin, text);

    while (text.empty())
    {
        setColor("5;31");
        cout << "Entry cannot be empty! Please enter your text: " << RESET;
        getline(cin, text);
    }
    // The first entry uses 0 as its previous seal. Every other entry uses the seal of the entry before it.
    unsigned int prevSeal = (count == 0) ? 0 : seals[count - 1];
    // Generate the seal using the date, text and previous seal.
    unsigned int seal = generateSeal(date + text + to_string(prevSeal), seed);

    dates[count] = date;
    texts[count] = text;
    originalTexts[count] = text;
    prevSeals[count] = prevSeal;
    seals[count] = seal;
    count++;

    cout << "\n";
    setColor("1;32");
    cout << theme.successMessage << endl
         << RESET;
    cout << "\n";
}

// 6. DISPLAY ALL ENTRIES

void displayAll(const string dates[], const string texts[], const unsigned int seals[], const unsigned int prevSeals[], int count, const Theme &theme)
{
    cout << "\n"
         << theme.displayLabel << "\n\n";
    if (count == 0)
    {
        setColor("1;33");
        cout << "No diary entries available!\n"
             << RESET;
        return;
    }
    setColor(theme.color);
    for (int i = 0; i < count; i++)
    {
        cout << "+" << theme.border << "+\n";
        // Show the entry's index and information.
        cout << "| ENTRY INDEX: " << i << " (Entry " << i + 1 << ")\n";
        cout << "| Date: " << dates[i] << "\n";
        cout << "| Entry: " << texts[i] << "\n";
        cout << "| Previous Seal: " << prevSeals[i] << "\n";
        cout << "| Diary Seal: " << seals[i] << "\n";
        setColor("38;2;255;105;180");
        cout << " | * SEAL GENERATED * | " << RESET << "\n";
        cout << "+" << theme.border << "+\n\n";
    }
    cout << RESET;
}

void displayAll(const string dates[], const string texts[], const unsigned int seals[], const unsigned int prevSeals[], int count, const Theme &theme)
{
    cout << "\n"
         << theme.displayLabel << "\n\n";
    if (count == 0)
    {
        setColor("1;33");
        cout << "No diary entries available!\n"
             << RESET;
        return;
    }
    setColor(theme.color);
    for (int i = 0; i < count; i++)
    {
        cout << "+" << theme.border << "+\n";
        // Show the entry's index and information.
        cout << "| ENTRY INDEX: " << i << " (Entry " << i + 1 << ")\n";
        cout << "| Date: " << dates[i] << "\n";
        cout << "| Entry: " << texts[i] << "\n";
        cout << "| Previous Seal: " << prevSeals[i] << "\n";
        cout << "| Diary Seal: " << seals[i] << "\n";
        setColor("38;2;255;105;180");
        cout << " | * SEAL GENERATED * | " << RESET << "\n";
        cout << "+" << theme.border << "+\n\n";
    }
    cout << RESET;
}
// 7. VERIFY THE DIARY
// Checks both the seal of each entry and its connection to the previous entry.
bool verifyDiary(
    const string dates[], const string texts[],
    const unsigned int seals[], const unsigned int prevSeals[],
    int count, unsigned int seed)
{

    if (count == 0)
    {
        setColor("1;33");
        cout << "No entries available to verify!\n"
             << RESET;
        return true;
    }
    cout << "\nStarting diary verification...\n";
    for (int i = 0; i < count; i++)
    {
        cout << "\nChecking Entry " << i + 1 << "...\n";
        // Recalculate the seal using the stored information.
        unsigned int calculatedSeal = generateSeal(
            dates[i] + texts[i] + to_string(prevSeals[i]), seed);
        // Check whether the calculated seal matches the stored seal.
        if (calculatedSeal != seals[i])
        {
            setColor("1;31");
            cout << "\nINTEGRITY CHECK FAILED!\n";
            cout << "Entry " << i + 1 << " has an incorrect seal.\n";
            cout << "Stored Seal: " << seals[i] << endl;
            cout << "Calculated Seal: " << calculatedSeal << endl
                 << RESET;
            return false;
        }
        // The first entry must have a previous seal of zero.
        if (i == 0)
        {
            if (prevSeals[i] != 0)
            {
                setColor("1;31");
                cout << "\nINTEGRITY CHECK FAILED!\n";
                cout << "Entry 1 has an incorrect previous seal.\n"
                     << RESET;
                return false;
            }
        }
        // Every other entry must point to the previous entry's seal.
        else if (prevSeals[i] != seals[i - 1])
        {
            setColor("1;31");
            cout << "\nINTEGRITY CHECK FAILED!\n";
            cout << "Entry " << i + 1
                 << " has an incorrect previous-seal link.\n"
                 << RESET;
            return false;
        }
        setColor("1;32");
        cout << "Entry " << i + 1 << " verified successfully!\n"
             << RESET;
    }
    setColor("1;32");
    cout << "\nDIARY VERIFIED SUCCESSFULLY!\n";
    cout << "All entries and previous-seal links are valid.\n"
         << RESET;
    return true;
}
// Function declaration
int getMenuChoice(int minChoice, int maxChoice);
// 8. TAMPER WITH AN ENTRY
// Returns true if the user chooses to update the stored seal.
bool tamperEntry(
    string dates[], string texts[], string originalTexts[],
    unsigned int seals[], unsigned int prevSeals[],
    int count, unsigned int seed, int &lastEntryIndex)
{

    if (count == 0)
    {
        setColor("1;33");
        cout << "No entries available to tamper with!\n"
             << RESET;
        return false;
    }
    // Ask the user which entry to change.
    cout << "\nEnter the entry index to tamper with (0 to "
         << count - 1 << "): ";
    int index = getMenuChoice(0, count - 1);
    string originalText = texts[index];
    unsigned int originalSeal = seals[index];
    // Save the text before changing it.
    originalTexts[index] = originalText;
    cout << "\nEnter the replacement text: ";
    getline(cin, texts[index]);
    // Do not allow an empty replacement.
    while (texts[index].empty())
    {
        setColor("5;31");
        cout << "Entry cannot be empty! Enter replacement text: " << RESET;
        getline(cin, texts[index]);
    }
    // Calculate what the new seal should be.
    unsigned int newSeal = generateSeal(
        dates[index] + texts[index] + to_string(prevSeals[index]), seed);
    lastEntryIndex = index;
    cout << "\nOriginal Text: " << originalText << endl;
    cout << "Tampered Text: " << texts[index] << endl;
    cout << "Original Stored Seal: " << originalSeal << endl;
    cout << "New Calculated Seal: " << newSeal << endl;
    // Ask whether the stored seal should also be changed.
    string choice;
    cout << "\nDo you want to update the stored seal? (yes/no): ";
    getline(cin, choice);

    while (choice != "yes" && choice != "no" &&
           choice != "YES" && choice != "NO" &&
           choice != "Yes" && choice != "No")
    {

        cout << "Please enter yes or no: ";
        getline(cin, choice);
    }

    if (choice == "yes" || choice == "YES" || choice == "Yes")
    {
        seals[index] = newSeal;
        setColor("1;32");
        cout << "\nStored seal updated successfully!\n"
             << RESET;
        return true;
    }
    setColor("1;33");
    cout << "\nStored seal has NOT been changed.\n"
         << RESET;
    return false;
}
// 9. UPDATE THE NEXT ENTRY'S PREVIOUS SEAL
// Updates the next entry's link after the current entry is re-sealed.
void updateNextPreviousSeal(
    unsigned int seals[], unsigned int prevSeals[],
    int count, int index)
{

    if (index < 0 || index >= count)
    {
        return;
    }
    if (index + 1 >= count)
    {
        setColor("1;33");
        cout << "\nThere is no next entry to update.\n"
             << RESET;
        return;
    }
    prevSeals[index + 1] = seals[index];
    setColor("1;32");
    cout << "\nPrevious-seal link for Entry " << index + 2 << " updated successfully!\n"
         << RESET;
}
// 10. SHOW HOW AN ENTRY'S SEAL IS CALCULATED
void showSealCalculation(
    const string dates[], const string texts[],
    const string originalTexts[],
    const unsigned int seals[], const unsigned int prevSeals[],
    int count, unsigned int seed, const Theme &theme, int index)
{

    if (index < 0 || index >= count)
    {
        setColor("1;33");
        cout << "Invalid entry index!\n"
             << RESET;
        return;
    }
    unsigned int calculatedSeal = generateSeal(dates[index] + texts[index] + to_string(prevSeals[index]), seed);
    cout << "\n"
         << theme.verifyLabel << "\n";
    cout << "------------------------------------------\n";
    cout << "Entry Number: " << index + 1 << endl;
    cout << "Date: " << dates[index] << endl;
    cout << "Previous Seal: " << prevSeals[index] << endl;
    cout << "\nOriginal Text: " << originalTexts[index] << endl;
    cout << "Current Text: " << texts[index] << endl;
    cout << "\nCombined Input:\n";
    cout << dates[index] + texts[index] + to_string(prevSeals[index]) << endl;
    cout << "\nCalculated Seal: " << calculatedSeal << endl;
    cout << "Stored Seal: " << seals[index] << endl;

    if (calculatedSeal == seals[index])
    {
        setColor("1;32");
        cout << "\nSEALS MATCH!\n"
             << RESET;
    }
    else
    {
        setColor("1;31");
        cout << "\nSEALS DO NOT MATCH!\n"
             << RESET;
    }
    cout << "------------------------------------------\n";
}
// 11. VALIDATE NUMBER INPUT
// Accepts only a complete number within the given range. For example, "2abc" and "hello" will be rejected.
int getMenuChoice(int minChoice, int maxChoice)
{
    string input;
    int choice;
    bool valid;

    while (true)
    {
        getline(cin, input);
        choice = 0;
        valid = !input.empty();

        for (int i = 0; i < (int)input.length(); i++)
        {
            // Reject letters, spaces and other characters.
            if (input[i] < '0' || input[i] > '9')
            {
                valid = false;
                break;
            }
            int digit = input[i] - '0';
            // Prevent numbers larger than the allowed maximum.
            if (digit > maxChoice ||
                choice > (maxChoice - digit) / 10)
            {
                valid = false;
                break;
            }
            choice = choice * 10 + digit;
        }
        if (valid && choice >= minChoice && choice <= maxChoice)
        {
            return choice;
        }
        setColor("5;31");
        cout << "Invalid input! Enter a number between " << minChoice << " and " << maxChoice << ": " << RESET;
    }
}

// SHOW THE SCENE FOR THE SELECTED DIARY THEME
void showThemeScene(int themeIndex, const Theme themes[])
{

    cout << "\n";
    setColor(themes[themeIndex].color);

    if (themeIndex == 0)
    {

        cout << "       ______________________________\n";
        cout << "      |                              |\n";
        cout << "      |       .------------.         |\n";
        cout << "      |       |  DEAR      |         |\n";
        cout << "      |       |  DIARY...  |         |\n";
        cout << "      |       |            |         |\n";
        cout << "      |       |  Today was |         |\n";
        cout << "      |       |  special.  |         |\n";
        cout << "      |       '------------'         |\n";
        cout << "      |                              |\n";
        cout << "      |   _________       ______     |\n";
        cout << "      |  |  PEN    |     |  INK |    |\n";
        cout << "      |__|_________|_____|______|____|\n";
    }
    else if (themeIndex == 1)
    {

        cout << "       ______________________________\n";
        cout << "      |          STUDY DESK          |\n";
        cout << "      |                              |\n";
        cout << "      |   _________      _________   |\n";
        cout << "      |  |  BOOK   |    | NOTES   |  |\n";
        cout << "      |  |_________|    |_________|  |\n";
        cout << "      |                              |\n";
        cout << "      |       _____________          |\n";
        cout << "      |      |  KNOWLEDGE  |         |\n";
        cout << "      |      |_____________|         |\n";
        cout << "      |                              |\n";
        cout << "      |______________________________|\n";
    }
    else if (themeIndex == 2)
    {

        cout << "       __________________________________\n";
        cout << "      |                                  |\n";
        cout << "      |       THE ROYAL PALACE           |\n";
        cout << "      |                                  |\n";
        cout << "      |          /\\        /\\            |\n";
        cout << "      |         /  \\______/  \\           |\n";
        cout << "      |        |              |          |\n";
        cout << "      |        |   ________   |          |\n";
        cout << "      |        |  |        |  |          |\n";
        cout << "      |        |  | THRONE |  |          |\n";
        cout << "      |        |  |________|  |          |\n";
        cout << "      |        |____|  |______|          |\n";
        cout << "      |             |__|                 |\n";
        cout << "      |                                  |\n";
        cout << "      |       THE KINGDOM REMEMBERS      |\n";
        cout << "      |__________________________________|\n";
    }
    else if (themeIndex == 3)
    {

        cout << "       __________________________________\n";
        cout << "      |                                  |\n";
        cout << "      |      CLASSIFIED CASE ROOM        |\n";
        cout << "      |                                  |\n";
        cout << "      |   +----------+    +----------+   |\n";
        cout << "      |   | EVIDENCE |----|  SUSPECT |   |\n";
        cout << "      |   |    01    |    |    02    |   |\n";
        cout << "      |   +----------+    +----------+   |\n";
        cout << "      |         \\            /           |\n";
        cout << "      |          \\          /            |\n";
        cout << "      |           +--------+             |\n";
        cout << "      |           |  CLUE  |             |\n";
        cout << "      |           +--------+             |\n";
        cout << "      |                                  |\n";
        cout << "      |       CASE STATUS: OPEN          |\n";
        cout << "      |__________________________________|\n";
    }
    else if (themeIndex == 4)
    {

        cout << "       __________________________________\n";
        cout << "      |                                  |\n";
        cout << "      |       GALACTIC COMMAND           |\n";
        cout << "      |                                  |\n";
        cout << "      |   .--------------------.         |\n";
        cout << "      |   |       RADAR        |         |\n";
        cout << "      |   |    .       *       |         |\n";
        cout << "      |   |         .          |         |\n";
        cout << "      |   |  *          .      |         |\n";
        cout << "      |   '--------------------'         |\n";
        cout << "      |                                  |\n";
        cout << "      |   [ NAVIGATION ]  [ SYSTEM ]     |\n";
        cout << "      |   [  ACTIVE     ]  [ ONLINE ]    |\n";
        cout << "      |                                  |\n";
        cout << "      |       >>> SEAL SECURED <<<       |\n";
        cout << "      |__________________________________|\n";
    }
    else if (themeIndex == 5)
    {

        cout << "       ______________________________\n";
        cout << "      |       HERO HEADQUARTERS      |\n";
        cout << "      |                              |\n";
        cout << "      |        __________            |\n";
        cout << "      |       |  HERO    |           |\n";
        cout << "      |       |  SUIT    |           |\n";
        cout << "      |       |__________|           |\n";
        cout << "      |                              |\n";
        cout << "      |  MISSION: PROTECT THE CITY   |\n";
        cout << "      |                              |\n";
        cout << "      |  STATUS: READY               |\n";
        cout << "      |______________________________|\n";
    }
    cout << RESET << "\n";
}
// 14. MAIN FUNCTION
int main()
{
    // Set up all six themes.
    Theme themes[6];
    setupThemes(themes);
    int currentTheme = 0;
    // Group seed: sum of the last four digits of the group IDs.
    unsigned int seed = 6533 + 8618 + 9529;
    // Arrays store the information for each diary entry.
    string dates[MAX];
    string texts[MAX];
    string originalTexts[MAX];
    unsigned int seals[MAX];
    unsigned int prevSeals[MAX];
    int count = 0;
    int choice;
    int lastEntryIndex = -1;
    // COVER PAGE
    setColor("1;32");
    cout << "\n";
    cout << "+==================================================+\n";
    cout << "|                                                  |\n";
    cout << "|          SECURE DIGITAL RECORD SYSTEM            |\n";
    cout << "|                                                  |\n";
    cout << "|              THE SEALED DIARY                    |\n";
    cout << "|                                                  |\n";
    cout << "|          DETECTING TAMPERING WITH                |\n";
    cout << "|             CHAINED CHECKSUMS                    |\n";
    cout << "|                                                  |\n";
    cout << "|--------------------------------------------------|\n";
    cout << "|                                                  |\n";
    cout << "|       A record is only trustworthy when          |\n";
    cout << "|          its integrity is preserved.             |\n";
    cout << "|                                                  |\n";
    cout << "|--------------------------------------------------|\n";
    cout << "|                                                  |\n";
    cout << "|       INTEGRITY  |  SECURITY  |  VERIFICATION    |\n";
    cout << "|                                                  |\n";
    cout << "+==================================================+\n";
    cout << "\nPress Enter to begin..." << RESET;
    cin.get();
    // TASK 1: SEAL DEMONSTRATION
    cout << "\n+==========================================+\n";
    cout << "|          TASK 1: SEAL DEMONSTRATION      |\n";
    cout << "+==========================================+\n";
    cout << "| TEXT                  | SEAL             |\n";
    cout << "|-----------------------+------------------|\n";
    cout << "| " << left << setw(22) << "Hello" << "| " << right << setw(16) << generateSeal("Hello", seed) << " |\n";
    cout << "| " << left << setw(22) << "Hellp" << "| " << right << setw(16) << generateSeal("Hellp", seed) << " |\n";
    cout << "| " << left << setw(22) << "hello" << "| " << right << setw(16) << generateSeal("hello", seed) << " |\n";
    cout << "+==========================================+\n";
    cout << "\nPress Enter to continue...";
    cin.get();
    // Let the user choose the diary's appearance
    currentTheme = chooseTheme(themes);
    // MAIN MENU
    do
    {
        setColor(themes[currentTheme].color);
        cout << "\n+==========================================+\n";
        cout << "| " << themes[currentTheme].welcomeTitle << "\n";
        cout << "+==========================================+\n";
        cout << "| 1. " << themes[currentTheme].addLabel << "\n";
        cout << "| 2. " << themes[currentTheme].displayLabel << "\n";
        cout << "| 3. " << themes[currentTheme].verifyLabel << "\n";
        cout << "| 4. " << themes[currentTheme].tamperLabel << "\n";
        cout << "| 5. Reveal Seal Calculation\n";
        cout << "| 6. Switch Diary Theme\n";
        cout << "| 7. " << themes[currentTheme].exitLabel << "\n";
        cout << "+==========================================+\n"
             << RESET;
        cout << "Enter your choice: ";
        choice = getMenuChoice(1, 7);
        // OPTION 1: ADD ENTRY
        if (choice == 1)
        {
            int oldCount = count;
            addEntry(
                dates, texts, originalTexts, seals, prevSeals,
                count, seed, themes[currentTheme]);
            // Remember the latest entry for the calculation display.
            if (count > oldCount)
            {
                lastEntryIndex = count - 1;
            }
        }
        // OPTION 2: DISPLAY ENTRIES
        else if (choice == 2)
        {
            displayAll(
                dates, texts, seals, prevSeals,
                count, themes[currentTheme]);
        }
        // OPTION 3: VERIFY DIARY
        else if (choice == 3)
        {
            verifyDiary(dates, texts, seals, prevSeals, count, seed);
        }
        // OPTION 4: TAMPER WITH AN ENTRY
        else if (choice == 4)
        {
            bool sealUpdated = tamperEntry(
                dates, texts, originalTexts, seals, prevSeals,
                count, seed, lastEntryIndex);
            // Only ask about the next link if the seal was re-generated.
            if (sealUpdated && lastEntryIndex + 1 < count)
            {
                string updateChoice;
                cout << "Update the next entry's previous seal? (yes/no): ";
                getline(cin, updateChoice);

                while (updateChoice != "yes" && updateChoice != "no" &&
                       updateChoice != "YES" && updateChoice != "NO" &&
                       updateChoice != "Yes" && updateChoice != "No")
                {
                    cout << "Please enter yes or no: ";
                    getline(cin, updateChoice);
                }

                if (updateChoice == "yes" ||
                    updateChoice == "YES" ||
                    updateChoice == "Yes")
                {
                    updateNextPreviousSeal(
                        seals, prevSeals, count, lastEntryIndex);
                }
            }
        }
        // OPTION 5: SHOW SEAL CALCULATION
        else if (choice == 5)
        {
            if (count == 0)
            {
                cout << "\nNo entries available!\n";
            }
            else
            {
                cout << "Enter entry index (0 to " << count - 1 << "): ";
                int index = getMenuChoice(0, count - 1);
                showSealCalculation(
                    dates, texts, originalTexts, seals, prevSeals,
                    count, seed, themes[currentTheme], index);
            }
        }
        // OPTION 6: CHANGE THEME
        else if (choice == 6)
        {
            currentTheme = chooseTheme(themes);
            cout << "\nTheme changed successfully!\n";
        }
        // OPTION 7: EXIT
        else if (choice == 7)
        {
            setColor(themes[currentTheme].color);
            cout << "\n"
                 << themes[currentTheme].exitLabel << "\n";
            cout << "Thank you for using The Sealed Diary!\n"
                 << RESET;
        }
    } while (choice != 7);
    return 0;
}
