// MatrixOperations.h - Student 4
// Add, subtract, multiply, power and transpose.
#ifndef MATRIX_OPERATIONS_H
#define MATRIX_OPERATIONS_H

#include <stdexcept>
#include "Matrix.h"

class MatrixOperations {
public:
    static Matrix add(const Matrix& a, const Matrix& b) { return combine(a, b, 1.0f); }
    static Matrix subtract(const Matrix& a, const Matrix& b) { return combine(a, b, -1.0f); }

    // result[i][j] = row i of a  times  column j of b
    static Matrix multiply(const Matrix& a, const Matrix& b) {
        if (a.getCols() != b.getRows())
            throw std::runtime_error("sizes do not match");

        Matrix result(a.getRows(), b.getCols());
        for (int i = 0; i < a.getRows(); i++)
            for (int j = 0; j < b.getCols(); j++) {
                Complex sum = 0;
                for (int k = 0; k < a.getCols(); k++)
                    sum += a.get(i, k) * b.get(k, j);
                result.set(i, j, sum);
            }
        return result;
    }

    // Fast power: A^5 = A^4 * A, so only about log2(p) steps are needed
    static Matrix power(Matrix base, long long p) {
        if (!base.isSquare() || p <= 0)
            throw std::runtime_error("bad power");

        Matrix result = identity(base.getRows());
        while (p > 0) {
            if (p % 2 == 1) result = multiply(result, base);
            p /= 2;
            if (p > 0) base = multiply(base, base);
        }
        return result;
    }

    // Rows become columns
    static Matrix transpose(const Matrix& a) {
        Matrix result(a.getCols(), a.getRows());
        for (int r = 0; r < a.getRows(); r++)
            for (int c = 0; c < a.getCols(); c++)
                result.set(c, r, a.get(r, c));
        return result;
    }

private:
    // a + sign * b   (sign is +1 to add, -1 to subtract)
    static Matrix combine(const Matrix& a, const Matrix& b, float sign) {
        if (a.getRows() != b.getRows() || a.getCols() != b.getCols())
            throw std::runtime_error("sizes do not match");

        Matrix result(a.getRows(), a.getCols());
        for (int r = 0; r < a.getRows(); r++)
            for (int c = 0; c < a.getCols(); c++)
                result.set(r, c, a.get(r, c) + sign * b.get(r, c));
        return result;
    }

    // Matrix with 1 on the diagonal, 0 elsewhere
    static Matrix identity(int n) {
        Matrix m(n, n);
        for (int i = 0; i < n; i++) m.set(i, i, 1.0f);
        return m;
    }
};

#endif
