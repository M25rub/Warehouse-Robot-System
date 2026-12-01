#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <climits>
#include <cstdlib>
using namespace std;

// ---------------- helper functions for text and keyboard input ----------------

string trimText(string text);
string upperText(string text);
string showName(string text);
bool validId(string id, string prefix);
int compareIds(string first, string second);
bool isWholeNumber(string text);
bool isDecimalNumber(string text);
int textToInt(string text);
double textToDouble(string text);
string readLine(string prompt);
int readInt(string prompt, int low, int high);
double readDouble(string prompt, double low, double high);
string readId(string prompt);
string readName(string prompt);
bool readYesNo(string prompt);

#endif
