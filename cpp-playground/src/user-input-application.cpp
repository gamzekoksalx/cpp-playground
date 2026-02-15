#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Reversal function: reverses all characters in a string
string reverseText(const string& text) {
    string reversed = text;

    // Swap characters from both ends moving toward center
    for (size_t i = 0; i < reversed.length() / 2; ++i) {
        char temp = reversed[i];
        reversed[i] = reversed[reversed.length() - 1 - i];
        reversed[reversed.length() - 1 - i] = temp;
    }

    return reversed;
}

int main() {
    string userInput;

    // Get input from user
    cout << "Enter text to append to CSC450_CT5_mod5.txt: ";
    getline(cin, userInput);

    // Open original file in append mode so existing data is preserved
    ofstream outFile("CSC450_CT5_mod5.txt", ios::app);
    if (!outFile) {
        cout << "Error opening CSC450_CT5_mod5.txt" << endl;
        return 1;
    }

    // Append user input with newline
    outFile << userInput << endl;
    outFile.close();

    // Read entire contents of original file
    ifstream inFile("CSC450_CT5_mod5.txt");
    if (!inFile) {
        cout << "Error reading CSC450_CT5_mod5.txt" << endl;
        return 1;
    }

    string fullText, line;

    // Combine all lines into single string (preserves line breaks)
    while (getline(inFile, line)) {
        fullText += line + "\n";
    }
    inFile.close();

    // Reverse all characters using reversal function
    string reversedText = reverseText(fullText);

    // Write reversed content to new file
    ofstream reverseFile("CSC450-mod5-reverse.txt");
    if (!reverseFile) {
        cout << "Error creating CSC450-mod5-reverse.txt" << endl;
        return 1;
    }

    reverseFile << reversedText;
    reverseFile.close();

    cout << "Data appended and reversed file created successfully." << endl;

    return 0;
}
