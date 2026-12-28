// test_calculator.cpp - written by Student 6
#include <iostream>
#include <string>
#include "Calculator.h"
using namespace std;

int failed = 0;

// Prints the result of one check
void check(const string& name, const string& actual, const string& expected) {
    bool ok = (actual == expected);
    if (!ok) failed++;
    cout << (ok ? "PASS  " : "FAIL  ") << name << "  ->  " << actual << endl;
}
#include <sstream>

// Runs the whole calculator on a text, like a user typing it
string runText(const string& input) {
    istringstream in(input);
    try { return Calculator::run(in); }
    catch (const exception&) { return "ERROR"; }
}

int main() {
    check("add", runText("[1 -2.5 3;4 5.25 6;7 8 9.12]\n+\n[3 4.2 10.2;12 -1 0;67 2 13]\n"),
          "[4 1.7 13.2;16 4.25 6;74 10 22.12]");
    check("power",       runText("[1 -2.5;4 5.2]\n^\n2\n"), "[-9 -15.5;24.8 17.04]");
    check("transpose",   runText("[1 -2.5;4 5.2]\nT\n"), "[1 4;-2.5 5.2]");
    check("determinant", runText("[1 -2.5;4 5.2]\nD\n"), "15.2");
    check("inverse",     runText("[1 -2.5;4 5.2]\nI\n"), "[0.3421 0.1645;-0.2632 0.0658]");
    check("bad matrix",  runText("[1 -2.5 10;4 5.2]\n"), "ERROR");
    check("D not square",runText("[1 -2.5 10;4 5.2 12]\nD\n"), "ERROR");
    check("bad multiply",runText("[1 -2.5 3;4 5.25 6;7 8 9.12]\n*\n[3 4.2 10.2;12 -1 0]\n"), "ERROR");
    check("bad operator",runText("[1]\n%\n"), "ERROR");
    check("power 2.5",   runText("[1]\n^\n2.5\n"), "ERROR");
    check("power 0",     runText("[1]\n^\n0\n"), "ERROR");
    check("no second",   runText("[1]\n+\n"), "ERROR");

    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
    return failed;
}
