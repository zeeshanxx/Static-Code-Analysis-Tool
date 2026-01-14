#include <iostream>

int unusedVariable;

void testFunction() {
    int x = 10;
    if (x > 0) {
        if (x > 5) {
            if (x > 8) {
                std::cout << x << std::endl;
            }
        }
    }
}

int main() {
    testFunction();
    return 0;
}
