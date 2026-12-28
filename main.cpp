// main.cpp - Student 6
// Prints only the result, or ERROR. No prompts.
#include <exception>
#include <iostream>
#include "Calculator.h"

int main() {
    try {
        std::cout << Calculator::run(std::cin) << std::endl;
    } catch (const std::exception&) {
        std::cout << "ERROR" << std::endl;
    }
    return 0;
}
