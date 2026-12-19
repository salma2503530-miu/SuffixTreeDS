#pragma once
#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Return_Button.H>
#include <FL/Fl_Multiline_Output.H>
#include <FL/fl_ask.H>
#include <string>
#include "LCSFinder.h"
#include "FileManager.h"
using namespace std;

Fl_Input *inputA, *inputB;
Fl_Multiline_Output *result;

// Puts [ ] around the match
string mark(string s, int pos, int len) {
    s.insert(pos + len, "]");
    s.insert(pos, "[");
    return s;
}

void onFind(Fl_Widget*, void*) {
    string a = inputA->value();
    string b = inputB->value();

    if (a.empty() || b.empty()) {
        result->value("Please enter both strings.");
        return;
    }

    LCSResult r = LCSFinder::find(a, b);
    string out;

    if (r.substring.empty()) {
        out = "No common substring.";
    } else {
        int len = (int)r.substring.size();

        out = "Longest common substring: " + r.substring + "\n" +
              "Length: " + to_string(len) + "\n" +
              "Start index in string 1: " + to_string(r.posA) + "\n" +
              "Start index in string 2: " + to_string(r.posB) + "\n" +
              "In string 1: " + mark(a, r.posA, len) + "\n" +
              "In string 2: " + mark(b, r.posB, len);
    }

    out += "\nSuffix tree nodes: " + to_string(r.nodeCount);
    result->value(out.c_str());
}

void onClear(Fl_Widget*, void*) {
    inputA->value("");
    inputB->value("");
    result->value("");
    inputA->take_focus();
}

void onLoad(Fl_Widget*, void*) {
    string a, b;

    if (!FileManager::load("input.txt", a, b)) {
        result->value("Could not read input.txt (it needs 2 lines).");
        return;
    }

    inputA->value(a.c_str());
    inputB->value(b.c_str());
    result->value("Loaded from input.txt");
}

void onSave(Fl_Widget*, void*) {
    string text = result->value();

    if (text.empty()) {
        result->value("Nothing to save yet.");
        return;
    }

    if (FileManager::save("output.txt", text))
        fl_message("Result saved to output.txt");
    else
        fl_message("Could not save the file.");
}

// Saves both input strings
void onSaveInput(Fl_Widget*, void*) {
    string a = inputA->value();
    string b = inputB->value();

    if (a.empty() || b.empty()) {
        result->value("Please enter both strings first.");
        return;
    }

    if (FileManager::saveInput("input.txt", a, b))
        fl_message("Input saved to input.txt");
    else
        fl_message("Could not save input file.");
}

Fl_Window* createWindow() {
    Fl_Window* window = new Fl_Window(480, 360, "LCS Finder - Suffix Tree");

    inputA = new Fl_Input(20, 35, 440, 28, "String 1:");
    inputA->align(FL_ALIGN_TOP_LEFT);

    inputB = new Fl_Input(20, 95, 440, 28, "String 2:");
    inputB->align(FL_ALIGN_TOP_LEFT);

    Fl_Return_Button* findButton =
        new Fl_Return_Button(20, 140, 120, 30, "Find LCS");
    findButton->callback(onFind);

    Fl_Button* clearButton =
        new Fl_Button(150, 140, 100, 30, "Clear");
    clearButton->callback(onClear);

    Fl_Button* loadButton =
        new Fl_Button(260, 140, 95, 30, "Load File");
    loadButton->callback(onLoad);

    Fl_Button* saveButton =
        new Fl_Button(365, 140, 95, 30, "Save Result");
    saveButton->callback(onSave);

    Fl_Button* saveInputButton =
        new Fl_Button(20, 175, 120, 30, "Save Input");
    saveInputButton->callback(onSaveInput);

    result = new Fl_Multiline_Output(20, 215, 440, 125);

    window->end();
    return window;
}