// NumberParser.h - Student 1
// Turns ONE piece of text (like "2.5", "-i" or "3+4i") into a complex number.
#ifndef NUMBER_PARSER_H
#define NUMBER_PARSER_H

#include <cmath>
#include <complex>
#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

class NumberParser {
public:
    // Real:    5   -2.5   +.5
    // Complex: 1+2i   3-i   -4.5i   i   (j can be used instead of i)
    static std::complex<float> parse(const std::string& text) {
        if (text.empty()) fail();

        char last = text[text.size() - 1];
        if (last != 'i' && last != 'j')              // no i at the end: real number
            return std::complex<float>(toFloat(text), 0.0f);

        std::string body = text.substr(0, text.size() - 1);   // remove the i

        // The last + or - (not the first character) starts the imaginary part
        std::size_t split = body.find_last_of("+-");
        float real = 0.0f;
        std::string imag = body;
        if (split != std::string::npos && split > 0) {
            real = toFloat(body.substr(0, split));
            imag = body.substr(split);
        }

        // "i", "+i" and "-i" mean 1, 1 and -1
        if (imag.empty() || imag == "+") return std::complex<float>(real, 1.0f);
        if (imag == "-") return std::complex<float>(real, -1.0f);
        return std::complex<float>(real, toFloat(imag));
    }

    // 0.1 stored as float is really 0.100000001. Rounding it to 7 digits
    // gives us back the 0.1 that was typed (used for accurate calculations).
    static double toDouble(float x) {
        std::ostringstream out;
        out << std::setprecision(7) << x;
        return std::atof(out.str().c_str());
    }

private:
    // Accepts only: optional sign, digits, at most one dot
    static float toFloat(const std::string& s) {
        bool hasDigit = false, hasDot = false;
        for (std::size_t k = 0; k < s.size(); k++) {
            char c = s[k];
            if (c >= '0' && c <= '9') hasDigit = true;
            else if (c == '.' && !hasDot) hasDot = true;
            else if ((c == '+' || c == '-') && k == 0) continue;
            else fail();
        }
        if (!hasDigit) fail();

        float value = static_cast<float>(std::atof(s.c_str()));
        if (!std::isfinite(value)) fail();           // too big for a float
        return value;
    }

    static void fail() { throw std::runtime_error("bad number"); }
};

#endif
