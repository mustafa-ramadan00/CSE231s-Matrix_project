// test_solver.cpp - written by Student 5
#include <iostream>
#include <string>
#include "MatrixSolver.h"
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

    check("determinant", NumberFormatter::format(MatrixSolver::determinant(a)), "15.2");
    check("inverse", MatrixSolver::inverse(a).toString(), "[0.3421 0.1645;-0.2632 0.0658]");
    check("A / A",   MatrixSolver::divide(a, a).toString(), "[1 0;0 1]");

    Matrix s(3, 3);                  // 1..9 is singular
    for (int i = 0; i < 9; i++) s.set(i / 3, i % 3, static_cast<float>(i + 1));
    check("det singular", NumberFormatter::format(MatrixSolver::determinant(s)), "0");

    string result = "no error";
    try { MatrixSolver::inverse(s); } catch (const exception&) { result = "ERROR"; }
    check("inverse singular", result, "ERROR");

    cout << (failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED") << endl;
    return failed;
}
