// test_number_parser.cpp - written by Student 1
#include <iostream>
#include <string>
#include "NumberParser.h"
using namespace std;

int failed = 0;

// Prints the result of one check
void check(const string& name, const string& actual, const string& expected) {
    bool ok = (actual == expected);
    if (!ok) failed++;
    cout << (ok ? "PASS  " : "FAIL  ") << name << "  ->  " << actual << endl;
}

// Parses the text and shows both parts, or ERROR
string parsed(const string& text) {
    try {
        complex<float> z = NumberParser::parse(text);
        return to_string(z.real()).substr(0, 5) + " , " + to_string(z.imag()).substr(0, 5);
    } catch (const exception&) { return "ERROR"; }
}

int main() {
    check("2.5",    parsed("2.5"),  "2.500 , 0.000");
    check("-5",     parsed("-5"),   "-5.00 , 0.000");
    check("1+2i",   parsed("1+2i"), "1.000 , 2.000");
    check("3-i",    parsed("3-i"),  "3.000 , -1.00");
    check("i",      parsed("i"),    "0.000 , 1.000");
    check("-4.5j",  parsed("-4.5j"),"0.000 , -4.50");
    check("abc",    parsed("abc"),  "ERROR");
    check("1..2",   parsed("1..2"), "ERROR");
    check("--1",    parsed("--1"),  "ERROR");
    check("1++2i",  parsed("1++2i"),"ERROR");
    check("nan",    parsed("nan"),  "ERROR");
    check("0x1A",   parsed("0x1A"), "ERROR");
    check("toDouble", NumberParser::toDouble(0.1f) == 0.1 ? "exact" : "not exact", "exact");

    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
    return failed;
}
