#include "UI.h"
#include<iostream>
#include<string>
using namespace std;

UI::UI() : mode(Mode::INTERACTIVE), inputFileName(""), outputFileName("") {}

// ---------- helpers ----------

// Throws away whatever is left on the current line, including the Enter.
void UI::skipRestOfLine() {
    char c = cin.get();
    while (c != '\n' && cin) {
        c = cin.get();
    }
}

// Prints the prompt, reads ONE word (it stops at a space or Enter), then
// discards the rest of the line. Returns "" if the input has ended.
string UI::readWord(const string& prompt) {
    cout << prompt;
    string word;
    cin >> word;
    skipRestOfLine();
    return word;
}

// Prints e.g. IDLE Cars [CarID, VT, PT]
void UI::printHeader(const string& title, char fill) {
    for (int i = 0; i < 15; i++) cout << fill;
    cout << ' ' << title << ' ';
    for (int i = 0; i < 15; i++) cout << fill;
    cout << '\n';
}

// -reading from the user

// If the input ends before a valid choice, the current mode is kept.
UI::Mode UI::readMode() {
    while (true) {
        cout << "Select program mode:\n"
            << "  1) Interactive\n"
            << "  2) Silent\n";
        string choice = readWord("Enter 1 or 2: ");

        if (choice == "1") {
            mode = Mode::INTERACTIVE;
            return mode;
        }
        if (choice == "2") {
            mode = Mode::SILENT;
            return mode;
        }
        if (!cin) {
            return mode;            // input ended: stop asking
        }
        cout << "Invalid choice. Please try again.\n\n";
    }
}

// File names must not contain spaces. Returns "" if the input has ended.
string UI::readInputFileName() {
    while (inputFileName.empty() && cin) {
        inputFileName = readWord("Enter the input file name: ");
    }
    return inputFileName;
}

string UI::readOutputFileName() {
    while (outputFileName.empty() && cin) {
        outputFileName = readWord("Enter the output file name: ");
    }
    return outputFileName;
}

// getters

UI::Mode UI::getMode() const { return mode; }

bool UI::isInteractive() const { return mode == Mode::INTERACTIVE; }

const string& UI::getInputFileName() const { return inputFileName; }

const string& UI::getOutputFileName() const { return outputFileName; }

// silent mode messages

void UI::printSilentStart() const {
    cout << "Simulation Starts in Silent mode ..." << endl;
}

void UI::printSilentEnd() const {
    cout << "Simulation ends, Output file created" << endl;
}

// waiting for  key

//void UI::waitForKey() const {
  //  skipRestOfLine();
//}
void UI::waitForKey() {                 // remove 'const' here and in UI.h
    string line;
    getline(cin, line);
    if (!line.empty() && (line[0] == 'r' || line[0] == 'R')) runToEnd = true;
}
