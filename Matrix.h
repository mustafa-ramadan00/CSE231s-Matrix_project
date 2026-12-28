// Matrix.h - Student 2
// NumberFormatter: number -> text.
// Matrix: stores the values and prints itself.
#ifndef MATRIX_H
#define MATRIX_H

#include <cmath>
#include <complex>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

typedef std::complex<float> Complex;

class NumberFormatter {
public:
    // Writes 5, -2.5, 1+2i, -i ... (never "+0i" and never "-0")
    static std::string format(std::complex<double> z) {
        std::string re = formatReal(z.real());
        std::string im = formatReal(z.imag());

        if (im == "0") return re;                    // purely real

        if (im == "1") im = "";                      // 1i  is written  i
        else if (im == "-1") im = "-";               // -1i is written -i

        if (re == "0") return im + "i";              // purely imaginary
        if (im.empty() || im[0] != '-') im = "+" + im;
        return re + im + "i";
    }

private:
    // Up to 4 digits after the dot (fewer for big numbers, because a
    // float is only exact to about 7 digits). Extra zeros are removed.
    static std::string formatReal(double x) {
        if (!std::isfinite(x)) throw std::runtime_error("overflow");

        std::ostringstream out;
        if (std::fabs(x) >= 1e15) {                  // huge: use 1e+20 style
            out << std::setprecision(7) << x;
            return out.str();
        }

        int digits = 1;                              // digits before the dot
        for (double t = std::fabs(x); t >= 10; t /= 10) digits++;
        int decimals = 7 - digits;
        if (decimals > 4) decimals = 4;
        if (decimals < 0) decimals = 0;

        out << std::fixed << std::setprecision(decimals) << x;
        std::string s = out.str();

        if (s.find('.') != std::string::npos) {
            while (s[s.size() - 1] == '0') s.erase(s.size() - 1);
            if (s[s.size() - 1] == '.') s.erase(s.size() - 1);
        }
        return (s == "-0") ? "0" : s;
    }
};

class Matrix {
private:
    int rows;
    int cols;
    std::vector<Complex> data;       // row after row in one list

public:
    // Creates a rows x cols matrix filled with zeros
    Matrix(int r, int c) : rows(r), cols(c), data(r * c) {}

    int getRows() const { return rows; }
    int getCols() const { return cols; }
    bool isSquare() const { return rows == cols; }

    Complex get(int r, int c) const { return data[r * cols + c]; }
    void set(int r, int c, Complex value) { data[r * cols + c] = value; }

    // Same format as the input: [1 2;3 4]
    std::string toString() const {
        std::string s = "[";
        for (int r = 0; r < rows; r++) {
            if (r > 0) s += ";";
            for (int c = 0; c < cols; c++) {
                if (c > 0) s += " ";
                Complex z = get(r, c);
                s += NumberFormatter::format(std::complex<double>(z.real(), z.imag()));
            }
        }
        return s + "]";
    }
};

#endif
