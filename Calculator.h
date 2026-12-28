// Calculator.h - Student 6
// Reads the input, picks the operation and returns the result text.
#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>
#include "Matrix.h"
#include "MatrixParser.h"
#include "MatrixOperations.h"
#include "MatrixSolver.h"

class Calculator {
public:
    // Reads everything from "in". Any wrong input throws an exception.
    static std::string run(std::istream& in) {
        Matrix a = MatrixParser::parse(readLine(in));
        std::string op = MatrixParser::trim(readLine(in));

        // Operators that need only one matrix
        if (op == "T") return MatrixOperations::transpose(a).toString();
        if (op == "D") return NumberFormatter::format(MatrixSolver::determinant(a));
        if (op == "I") return MatrixSolver::inverse(a).toString();

        // Power needs a number
        if (op == "^") {
            long long p = parsePower(readLine(in));
            return MatrixOperations::power(a, p).toString();
        }

        // Check the operator BEFORE waiting for a second matrix
        if (op != "+" && op != "-" && op != "*" && op != "/")
            throw std::runtime_error("unknown operator");

        Matrix b = MatrixParser::parse(readLine(in));
        if (op == "+") return MatrixOperations::add(a, b).toString();
        if (op == "-") return MatrixOperations::subtract(a, b).toString();
        if (op == "*") return MatrixOperations::multiply(a, b).toString();
        return MatrixSolver::divide(a, b).toString();
    }

    // Only digits and bigger than 0 ("2.5", "-1", "0", "abc" are errors)
    static long long parsePower(const std::string& line) {
        std::string s = MatrixParser::trim(line);
        if (s.empty() || s.size() > 18 ||
            s.find_first_not_of("0123456789") != std::string::npos)
            throw std::runtime_error("bad power");

        long long p = std::atoll(s.c_str());
        if (p == 0) throw std::runtime_error("bad power");
        return p;
    }

private:
    static std::string readLine(std::istream& in) {
        std::string line;
        if (!std::getline(in, line)) throw std::runtime_error("missing input");
        return line;
    }
};

#endif
