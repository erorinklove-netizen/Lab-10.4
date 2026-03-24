#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    string inputFileName = "input.txt";
    string outputFileName = "result.txt";

    // --- STEP 1: Input strings and save to file ---
    ofstream fout(inputFileName);
    if (!fout.is_open()) {
        cerr << "Error opening file for writing!" << endl;
        return 1;
    }

    cout << "Enter lines (press Enter on an empty line to finish):" << endl;
    string line;
    while (getline(cin, line) && !line.empty()) {
        fout << line << endl;
    }
    fout.close();

    // --- STEP 2: Analyze the file ---
    ifstream fin(inputFileName);
    if (!fin.is_open()) {
        cerr << "Error opening file for reading!" << endl;
        return 1;
    }

    char startChar, endChar;
    cout << "Enter the starting character to search for: ";
    cin >> startChar;
    cout << "Enter the ending character to search for: ";
    cin >> endChar;

    int totalLines = 0;
    int emptyLines = 0;
    size_t maxLength = 0;
    string targetLine = "No matching line found";
    bool foundTarget = false;

    // We need to clear the newline from the buffer after cin >> endChar
    string temp;
    getline(fin, temp);

    // Resetting file pointer to the beginning to analyze all lines
    fin.clear();
    fin.seekg(0);

    while (getline(fin, line)) {
        totalLines++;

        if (line.empty()) {
            emptyLines++;
        }

        if (line.length() > maxLength) {
            maxLength = line.length();
        }

        if (!line.empty() && line.front() == startChar && line.back() == endChar && !foundTarget) {
            targetLine = line;
            foundTarget = true;
        }
    }
    fin.close();

    // --- STEP 3: Write results to a new file ---
    ofstream resOut(outputFileName);
    if (resOut.is_open()) {
        resOut << "Total lines: " << totalLines << endl;
        resOut << "Max line length: " << maxLength << endl;
        resOut << "Empty lines count: " << emptyLines << endl;
        resOut << "First line starting with '" << startChar << "' and ending with '" << endChar << "': " << targetLine << endl;
        resOut.close();

        cout << "\nAnalysis complete. Results saved to " << outputFileName << endl;
    }

    return 0;
}