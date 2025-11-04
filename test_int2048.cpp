#include "src/include/int2048.h"
#include <iostream>
#include <cassert>

using namespace sjtu;

void test_basic_operations() {
    std::cout << "Testing basic operations..." << std::endl;

    // Test constructors
    int2048 a;
    int2048 b(123);
    int2048 c("456789123456789");
    int2048 d("-987654321987654321");

    // Test basic addition
    int2048 e = add(b, int2048(877));
    assert(e == int2048(1000));

    // Test subtraction
    int2048 f = minus(c, int2048("456789123456788"));
    assert(f == int2048(1));

    std::cout << "Basic operations passed!" << std::endl;
}

void test_operator_overloading() {
    std::cout << "Testing operator overloading..." << std::endl;

    int2048 a("123456789123456789");
    int2048 b("987654321987654321");

    // Test arithmetic operators
    int2048 sum = a + b;
    assert(sum == int2048("1111111111111111110"));

    int2048 diff = b - a;
    assert(diff == int2048("864197532864197532"));

    int2048 prod = a * int2048(2);
    assert(prod == int2048("246913578246913578"));

    // Test comparison operators
    assert(a < b);
    assert(b > a);
    assert(a == a);
    assert(a != b);

    std::cout << "Operator overloading passed!" << std::endl;
}

void test_division_modulo() {
    std::cout << "Testing division and modulo..." << std::endl;

    // Test positive division
    int2048 a(10);
    int2048 b(3);
    assert(a / b == int2048(3));  // floor division
    assert(a % b == int2048(1));

    // Test negative division (floor division behavior)
    int2048 c(-10);
    int2048 d(3);
    assert(c / d == int2048(-4));  // floor division: -3.333... -> -4
    assert(c % d == int2048(2));   // remainder: c - (c/d)*d = -10 - (-4)*3 = 2

    int2048 e(10);
    int2048 f(-3);
    assert(e / f == int2048(-4));  // floor division: -3.333... -> -4
    assert(e % f == int2048(-2));  // remainder: e - (e/f)*f = 10 - (-4)*(-3) = -2

    int2048 g(-10);
    int2048 h(-3);
    assert(g / h == int2048(3));   // floor division: 3.333... -> 3
    assert(g % h == int2048(-1));  // remainder: g - (g/h)*h = -10 - 3*(-3) = -1

    std::cout << "Division and modulo passed!" << std::endl;
}

void test_stream_operations() {
    std::cout << "Testing stream operations..." << std::endl;

    int2048 a;
    std::istringstream iss("123456789987654321");
    iss >> a;

    std::ostringstream oss;
    oss << a;
    assert(oss.str() == "123456789987654321");

    std::cout << "Stream operations passed!" << std::endl;
}

int main() {
    try {
        test_basic_operations();
        test_operator_overloading();
        test_division_modulo();
        test_stream_operations();

        std::cout << "All tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << std::endl;
        return 1;
    }
}