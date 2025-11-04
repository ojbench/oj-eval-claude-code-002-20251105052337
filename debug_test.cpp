#include "src/include/int2048.h"
#include <iostream>

using namespace sjtu;

int main() {
    int2048 c(-10);
    int2048 d(3);

    std::cout << "c = " << c << std::endl;
    std::cout << "d = " << d << std::endl;
    std::cout << "c / d = " << (c / d) << std::endl;
    std::cout << "Expected: -4" << std::endl;

    return 0;
}