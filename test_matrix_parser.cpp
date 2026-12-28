// test_matrix_parser.cpp - written by Student 3
#include <iostream>
#include <string>
#include "MatrixParser.h"
using namespace std;

int failed = 0;

// Prints the result of one check
void check(const string& name, const string& actual, const string& expected) {
    bool ok = (actual == expected);
    if (!ok) failed++;
    cout << (ok ? "PASS  " : "FAIL  ") << name << "  ->  " << actual << endl;
}

// Parses and prints the matrix back, or ERROR
string parsed(const string& text) {
    try { return MatrixParser::parse(text).toString(); }
    catch (const exception&) { return "ERROR"; }
}

int main() {
    check("sample",        parsed("[10 2.13 3;-5 0 4;16.5 1 8]"), "[10 2.13 3;-5 0 4;16.5 1 8]");
    check("complex",       parsed("[1+2i -i]"), "[1+2i -i]");
    check("uneven rows",   parsed("[1 -2.5 10;4 5.2]"), "ERROR");
    check("no bracket",    parsed("[1 2"), "ERROR");
    check("empty",         parsed("[]"), "ERROR");
    check("empty row",     parsed("[1 2;]"), "ERROR");
    check("comma",         parsed("[1,2]"), "ERROR");
    check("extra text",    parsed("[1 2]x"), "ERROR");

    string big = "[1";
    for (int i = 0; i < 100; i++) big += " 1";   // 101 values
    check("too big",       parsed(big + "]"), "ERROR");

    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
    return failed;
}
