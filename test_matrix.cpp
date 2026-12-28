// test_matrix.cpp - written by Student 2
#include <iostream>
#include <string>
#include "Matrix.h"
using namespace std;

int failed = 0;

// Prints the result of one check
void check(const string& name, const string& actual, const string& expected) {
    bool ok = (actual == expected);
    if (!ok) failed++;
    cout << (ok ? "PASS  " : "FAIL  ") << name << "  ->  " << actual << endl;
}

int main() {
    Matrix a(1, 2), b(1, 2);
    a.set(0, 0, Complex(1, 2));   a.set(0, 1, -2.5f);
    b.set(0, 0, Complex(1, -2));  b.set(0, 1, 2.5f);

    check("toString", a.toString(), "[1+2i -2.5]");
    check("-i",       NumberFormatter::format(complex<double>(0, -1)), "-i");
    check("no -0",    NumberFormatter::format(-0.00000001), "0");
    check("4 digits", NumberFormatter::format(0.065789), "0.0658");

    check("set/get",  NumberFormatter::format(complex<double>(a.get(0, 1).real(), 0)), "-2.5");
    check("zeros",    Matrix(2, 2).toString(), "[0 0;0 0]");
    check("isSquare", a.isSquare() ? "yes" : "no", "no");
    check("size",     to_string(a.getRows()) + "x" + to_string(a.getCols()), "1x2");
    check("second",   b.toString(), "[1-2i 2.5]");

    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
    return failed;
}
