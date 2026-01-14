#include "../include/code_analyzer.h"
#include <iostream>

int main() {
    CodeAnalyzer analyzer;

    if (!analyzer.loadFile("examples/sample_code.cpp")) {
        return 1;
    }

    analyzer.analyze();
    return 0;
}
