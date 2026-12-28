// MatrixParser.h - Student 3
// Turns a line like [1 2;3 4] into a Matrix and checks the format.
#ifndef MATRIX_PARSER_H
#define MATRIX_PARSER_H

#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Matrix.h"
#include "NumberParser.h"

class MatrixParser {
public:
    static const int MAX_SIZE = 100;

    // Removes spaces, tabs and new-line characters from both ends
    static std::string trim(const std::string& s) {
        std::size_t first = s.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        std::size_t last = s.find_last_not_of(" \t\r\n");
        return s.substr(first, last - first + 1);
    }

    static Matrix parse(const std::string& line) {
        std::string text = trim(line);
        if (text.size() < 2 || text[0] != '[' || text[text.size() - 1] != ']')
            fail();                                  // brackets are missing

        std::vector<std::string> rowTexts = splitRows(text.substr(1, text.size() - 2));
        if (rowTexts.size() > MAX_SIZE) fail();

        std::vector<std::vector<Complex> > rows;
        for (std::size_t r = 0; r < rowTexts.size(); r++) {
            rows.push_back(parseRow(rowTexts[r]));
            if (rows[r].size() != rows[0].size()) fail();   // uneven rows
        }

        Matrix m(rows.size(), rows[0].size());
        for (int r = 0; r < m.getRows(); r++)
            for (int c = 0; c < m.getCols(); c++)
                m.set(r, c, rows[r][c]);
        return m;
    }

private:
    // Cuts the text at every ';' (empty pieces are kept so we can reject them)
    static std::vector<std::string> splitRows(const std::string& s) {
        std::vector<std::string> parts(1);
        for (std::size_t k = 0; k < s.size(); k++) {
            if (s[k] == ';') parts.push_back("");
            else parts.back() += s[k];
        }
        return parts;
    }

    // Reads the values of one row, separated by spaces
    static std::vector<Complex> parseRow(const std::string& rowText) {
        std::istringstream in(rowText);
        std::vector<Complex> values;
        std::string word;
        while (in >> word) {
            values.push_back(NumberParser::parse(word));
            if (values.size() > MAX_SIZE) fail();
        }
        if (values.empty()) fail();                  // empty row
        return values;
    }

    static void fail() { throw std::runtime_error("bad matrix"); }
};

#endif
