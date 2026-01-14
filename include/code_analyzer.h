#ifndef CODE_ANALYZER_H
#define CODE_ANALYZER_H

#include <string>
#include <vector>

class CodeAnalyzer {
private:
    std::vector<std::string> lines;
    void checkDeepNesting(int maxDepth);
    void checkLargeFunctions(int maxLines);
    void checkUnusedVariables();

public:
    bool loadFile(const std::string& filename);
    void analyze();
};

#endif
