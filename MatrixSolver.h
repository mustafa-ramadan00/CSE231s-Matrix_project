// MatrixSolver.h - Student 5
// Determinant, inverse and divide using Gaussian elimination.
#ifndef MATRIX_SOLVER_H
#define MATRIX_SOLVER_H

#include <complex>
#include <stdexcept>
#include <utility>
#include <vector>
#include "Matrix.h"
#include "MatrixOperations.h"
#include "NumberParser.h"

class MatrixSolver {
private:
    // We calculate in double (more accurate), the matrix itself stays float
    typedef std::complex<double> Value;
    typedef std::vector<std::vector<Value> > Table;

public:
    // After reduce() only the diagonal is left: determinant = its product
    static Value determinant(const Matrix& m) {
        if (!m.isSquare()) throw std::runtime_error("not square");

        Table a = toTable(m);
        Table none(a.size());                    // no second table needed
        int sign = 1;
        if (!reduce(a, none, sign)) return 0.0;  // singular matrix

        Value det = static_cast<double>(sign);
        for (std::size_t i = 0; i < a.size(); i++) det *= a[i][i];
        return det;
    }

    // Do the same row steps on A and on the identity matrix I.
    // When A becomes diagonal, divide each row and I becomes the inverse.
    static Matrix inverse(const Matrix& m) {
        if (!m.isSquare()) throw std::runtime_error("not square");

        int n = m.getRows();
        Table a = toTable(m);
        Table inv(n, std::vector<Value>(n, 0.0));
        for (int i = 0; i < n; i++) inv[i][i] = 1.0;

        int sign = 1;
        if (!reduce(a, inv, sign)) throw std::runtime_error("singular");

        Matrix result(n, n);
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++) {
                Value v = inv[r][c] / a[r][r];
                result.set(r, c, Complex(static_cast<float>(v.real()),
                                         static_cast<float>(v.imag())));
            }
        return result;
    }

    // A / B  =  A * inverse(B)
    static Matrix divide(const Matrix& a, const Matrix& b) {
        return MatrixOperations::multiply(a, inverse(b));
    }

private:
    // Turns A into a diagonal matrix using row operations (also applied to b).
    // sign flips on every row swap. Returns false if A is singular.
    static bool reduce(Table& a, Table& b, int& sign) {
        int n = static_cast<int>(a.size());
        std::vector<double> limit = noiseLimits(a);

        for (int col = 0; col < n; col++) {
            // Pivot: the biggest value in this column, from row col downwards
            int p = col;
            for (int r = col + 1; r < n; r++)
                if (std::abs(a[r][col]) > std::abs(a[p][col])) p = r;
            if (a[p][col] == 0.0) return false;

            if (p != col) {
                std::swap(a[p], a[col]);
                std::swap(b[p], b[col]);
                sign = -sign;
            }

            // Make every other value in this column 0
            for (int r = 0; r < n; r++) {
                Value factor = a[r][col] / a[col][col];
                if (r == col || factor == 0.0) continue;

                for (int c = col; c < n; c++) {
                    if (a[col][c] == 0.0) continue;
                    a[r][c] -= factor * a[col][c];
                    // Below the pivot, a tiny leftover is only rounding noise
                    if (r > col && std::abs(a[r][c]) <= limit[c]) a[r][c] = 0.0;
                }
                for (std::size_t c = 0; c < b[r].size(); c++)
                    b[r][c] -= factor * b[col][c];
            }
        }
        return true;
    }

    // Rounding can leave a tiny number where the true answer is 0, so anything
    // extremely small compared with its column counts as 0.
    // This is how we detect singular matrices like [1 2 3;4 5 6;7 8 9].
    static std::vector<double> noiseLimits(const Table& a) {
        std::vector<double> limit(a.size(), 0.0);
        for (std::size_t r = 0; r < a.size(); r++)
            for (std::size_t c = 0; c < a.size(); c++)
                if (std::abs(a[r][c]) > limit[c]) limit[c] = std::abs(a[r][c]);
        for (std::size_t c = 0; c < a.size(); c++) limit[c] *= 1e-12;
        return limit;
    }

    static Table toTable(const Matrix& m) {
        Table t(m.getRows(), std::vector<Value>(m.getCols()));
        for (int r = 0; r < m.getRows(); r++)
            for (int c = 0; c < m.getCols(); c++)
                t[r][c] = Value(NumberParser::toDouble(m.get(r, c).real()),
                                NumberParser::toDouble(m.get(r, c).imag()));
        return t;
    }
};

#endif
