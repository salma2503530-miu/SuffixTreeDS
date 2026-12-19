#pragma once
#include <fstream>
#include <string>
using namespace std;

class FileManager {
public:
    // Reads the two strings from the first two lines of a file
    static bool load(const string& name, string& a, string& b) {
        ifstream file(name);

        if (!file) return false;

        if (!getline(file, a) || !getline(file, b))
            return false;

        // Remove the '\r' that Windows files have at the end of a line
        if (!a.empty() && a.back() == '\r') a.pop_back();
        if (!b.empty() && b.back() == '\r') b.pop_back();

        return true;
    }

    // Saves the result text to a file
    static bool save(const string& name, const string& text) {
        ofstream file(name);

        if (!file) return false;

        file << text << endl;

        return true;
    }

    // Saves the two input strings to a file
    static bool saveInput(const string& name, const string& a, const string& b) {
        ofstream file(name);

        if (!file) return false;

        file << a << endl;
        file << b << endl;

        return true;
    }
};