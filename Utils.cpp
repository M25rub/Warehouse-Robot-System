#include "Utils.h"

// removes spaces, tabs and line endings from both sides of a line
string trimText(string text) {
    int start = 0;
    int end = (int)text.length() - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r' || text[start] == '\n')) {
        start++; }
    while (end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\r' || text[end] == '\n')) {
        end--; }
    if (start > end) {
        return ""; }
    return text.substr(start, end - start + 1); }

// changes small letters to capital so rb01 and RB01 mean the same robot
string upperText(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = text[i] - 'a' + 'A'; } }
    return text; }

// names in files use underscores instead of spaces, this shows them with spaces
string showName(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == '_') {
            text[i] = ' '; } }
    return text; }

// checks that an id is exactly the prefix followed by digits, like RK04
bool validId(string id, string prefix) {
    int prefixLength = prefix.length();
    if ((int)id.length() <= prefixLength) {
        return false; }
    if (id.substr(0, prefixLength) != prefix) {
        return false; }
    for (int i = prefixLength; i < (int)id.length(); i++) {
        if (id[i] < '0' || id[i] > '9') {
            return false; } }
    return true; }

// compares ids so that RK2 comes before RK10, gives negative, zero or positive
int compareIds(string first, string second) {
    if (first.length() < second.length()) {
        return -1; }
    if (first.length() > second.length()) {
        return 1; }
    if (first < second) {
        return -1; }
    if (first > second) {
        return 1; }
    return 0; }

// true when the text is a whole number that fits safely in an int
bool isWholeNumber(string text) {
    if (text == "") {
        return false; }
    int start = 0;
    if (text[0] == '-' || text[0] == '+') {
        start = 1; }
    if (start == (int)text.length() || (int)text.length() - start > 9) {
        return false; }
    for (int i = start; i < (int)text.length(); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false; } }
    return true; }

// true when the text is a decimal number like 2.5 or 12
bool isDecimalNumber(string text) {
    if (text == "" || text.length() > 12) {
        return false; }
    int start = 0;
    if (text[0] == '-' || text[0] == '+') {
        start = 1; }
    int digits = 0;
    int dots = 0;
    for (int i = start; i < (int)text.length(); i++) {
        if (text[i] == '.') {
            dots++; }
        else if (text[i] >= '0' && text[i] <= '9') {
            digits++; }
        else {
            return false; } }
    return digits > 0 && dots <= 1; }

// turns checked text into an int by hand
int textToInt(string text) {
    int value = 0;
    bool negative = false;
    int start = 0;
    if (text[0] == '-' || text[0] == '+') {
        negative = text[0] == '-';
        start = 1; }
    for (int i = start; i < (int)text.length(); i++) {
        value = value * 10 + (text[i] - '0'); }
    if (negative) {
        return -value; }
    return value; }

// turns checked text into a double
double textToDouble(string text) {
    stringstream reader(text);
    double value = 0;
    reader >> value;
    return value; }

// reads a full line from the keyboard and closes the program cleanly if input ends
string readLine(string prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        cout << endl << "Input ended. Closing the program." << endl;
        exit(0); }
    return trimText(line); }

// keeps asking until the user types a whole number inside the allowed range
int readInt(string prompt, int low, int high) {
    while (true) {
        string line = readLine(prompt);
        if (isWholeNumber(line)) {
            int value = textToInt(line);
            if (value >= low && value <= high) {
                return value; } }
        cout << "Invalid input. Please enter a whole number from " << low << " to " << high << "." << endl; } }

// keeps asking until the user types a decimal number inside the allowed range
double readDouble(string prompt, double low, double high) {
    while (true) {
        string line = readLine(prompt);
        if (isDecimalNumber(line)) {
            double value = textToDouble(line);
            if (value >= low && value <= high) {
                return value; } }
        cout << "Invalid input. Please enter a number from " << low << " to " << high << "." << endl; } }

// reads an id (no spaces) and returns it in capital letters
string readId(string prompt) {
    while (true) {
        string line = upperText(readLine(prompt));
        if (line != "" && line.find(' ') == string::npos) {
            return line; }
        cout << "Invalid input. IDs cannot be empty or contain spaces." << endl; } }

// reads a non empty name, spaces are stored as underscores to keep files consistent
string readName(string prompt) {
    while (true) {
        string line = readLine(prompt);
        if (line != "") {
            for (int i = 0; i < (int)line.length(); i++) {
                if (line[i] == ' ') {
                    line[i] = '_'; } }
            return line; }
        cout << "Name cannot be empty." << endl; } }

// asks a yes or no question
bool readYesNo(string prompt) {
    while (true) {
        string line = upperText(readLine(prompt));
        if (line == "Y" || line == "YES") {
            return true; }
        if (line == "N" || line == "NO") {
            return false; }
        cout << "Please type y or n." << endl; } }
