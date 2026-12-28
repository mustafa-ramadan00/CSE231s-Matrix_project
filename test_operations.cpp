// test_operations.cpp - written by Student 4
#include <iostream>
#include <string>
#include "MatrixOperations.h"
using namespace std;

int failed = 0;

// Prints the result of one check
void check(const string& name, const string& actual, const string& expected) {
    bool ok = (actual == expected);
    if (!ok) failed++;
    cout << (ok ? "PASS  " : "FAIL  ") << name << "  ->  " << actual << endl;
}

int main() {
    Matrix a(2, 2);                  // [1 -2.5;4 5.2]
    a.set(0, 0, 1);  a.set(0, 1, -2.5f);
    a.set(1, 0, 4);  a.set(1, 1, 5.2f);

    check("add",       MatrixOperations::add(a, a).toString(), "[2 -5;8 10.4]");
    check("subtract",  MatrixOperations::subtract(a, a).toString(), "[0 0;0 0]");
    check("transpose", MatrixOperations::transpose(a).toString(), "[1 4;-2.5 5.2]");
    check("multiply",  MatrixOperations::multiply(a, a).toString(), "[-9 -15.5;24.8 17.04]");
    check("power 2",   MatrixOperations::power(a, 2).toString(), "[-9 -15.5;24.8 17.04]");
    check("power 1",   MatrixOperations::power(a, 1).toString(), "[1 -2.5;4 5.2]");

    Matrix z(1, 1);
    z.set(0, 0, Complex(0, 1));      // i^2 = -1
    check("i squared", MatrixOperations::power(z, 2).toString(), "[-1]");

    string result = "no error";
    try { MatrixOperations::multiply(a, Matrix(3, 2)); } catch (const exception&) { result = "ERROR"; }
    check("size mismatch", result, "ERROR");

    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
    return failed;
}
