#include "src/include/int2048.h"
#include <iostream>

using namespace sjtu;

int main() {
    int2048 c(-10);
    int2048 d(3);

    std::cout << "c = " << c << std::endl;
    std::cout << "d = " << d << std::endl;

    // Test with absolute values
    int2048 abs_c(10);
    int2048 abs_d(3);
    std::cout << "abs_c / abs_d = " << (abs_c / abs_d) << std::endl;
    std::cout << "abs_c % abs_d = " << (abs_c % abs_d) << std::endl;

    return 0;
}