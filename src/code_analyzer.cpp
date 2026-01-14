#include "../include/code_analyzer.h"
#include <fstream>
#include <iostream>
#include <unordered_map>

bool CodeAnalyzer::loadFile(const std::string& filename) {
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        std::cerr << "Failed to open source file\n";
        return false;
    }

    while (getline(file, line)) {
        lines.push_back(line);
    }
    return true;
}

void CodeAnalyzer::checkDeepNesting(int maxDepth) {
    int depth = 0;
    for (size_t i = 0; i < lines.size(); i++) {
        for (char c : lines[i]) {
            if (c == '{') depth++;
            if (c == '}') depth--;
        }
        if (depth > maxDepth) {
            std::cout << "[Warning] Deep nesting at line "
                      << i + 1 << " (depth " << depth << ")\n";
        }
    }
}

void CodeAnalyzer::checkLargeFunctions(int maxLines) {
    int currentLines = 0;
    bool insideFunction = false;

    for (size_t i = 0; i < lines.size(); i++) {
        if (lines[i].find("(") != std::string::npos &&
            lines[i].find(")") != std::string::npos &&
            lines[i].find("{") != std::string::npos) {
            insideFunction = true;
            currentLines = 0;
        }

        if (insideFunction) {
            currentLines++;
        }

        if (insideFunction && lines[i].find("}") != std::string::npos) {
            if (currentLines > maxLines) {
                std::cout << "[Warning] Large function ending at line "
                          << i + 1 << " (" << currentLines << " lines)\n";
            }
            insideFunction = false;
        }
    }
}

void CodeAnalyzer::checkUnusedVariables() {
    std::unordered_map<std::string, int> declarationCount;
    std::unordered_map<std::string, int> usageCount;

    for (const auto& line : lines) {
        if (line.find("int ") != std::string::npos) {
            std::string var = line.substr(line.find("int ") + 4);
            var = var.substr(0, var.find(";"));
            declarationCount[var]++;
        }

        for (const auto& entry : declarationCount) {
            if (line.find(entry.first) != std::string::npos) {
                usageCount[entry.first]++;
            }
        }
    }

    for (const auto& entry : declarationCount) {
        if (usageCount[entry.first] <= 1) {
            std::cout << "[Warning] Unused variable: "
                      << entry.first << "\n";
        }
    }
}

void CodeAnalyzer::analyze() {
    checkDeepNesting(3);
    checkLargeFunctions(40);
    checkUnusedVariables();
}
