#pragma once
#ifndef SJTU_BIGINTEGER
#define SJTU_BIGINTEGER

// Integer 1:
// Implement a signed big integer class that only needs to support simple addition and subtraction

// Integer 2:
// Implement a signed big integer class that supports addition, subtraction, multiplication, and division, and overload related operators

// Do not use any header files other than the following
#include <complex>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>

// Do not use "using namespace std;"

namespace sjtu {
class int2048 {
private:
  int sign; // 1 for positive, -1 for negative
  std::vector<int> data; // digits stored in base 10^9, little-endian

public:
  // Constructors
  int2048();
  int2048(long long);
  int2048(const std::string &);
  int2048(const int2048 &);

  // The parameter types of the following functions are for reference only, you can choose to use constant references or not
  // If needed, you can add other required functions yourself
  // ===================================
  // Integer1
  // ===================================

  // Read a big integer
  void read(const std::string &);
  // Output the stored big integer, no need for newline
  void print();

  // Add a big integer
  int2048 &add(const int2048 &);
  // Return the sum of two big integers
  friend int2048 add(int2048, const int2048 &);

  // Subtract a big integer
  int2048 &minus(const int2048 &);
  // Return the difference of two big integers
  friend int2048 minus(int2048, const int2048 &);

  // ===================================
  // Integer2
  // ===================================

  int2048 operator+() const;
  int2048 operator-() const;

  int2048 &operator=(const int2048 &);

  int2048 &operator+=(const int2048 &);
  friend int2048 operator+(int2048, const int2048 &);

  int2048 &operator-=(const int2048 &);
  friend int2048 operator-(int2048, const int2048 &);

  int2048 &operator*=(const int2048 &);
  friend int2048 operator*(int2048, const int2048 &);

  int2048 &operator/=(const int2048 &);
  friend int2048 operator/(int2048, const int2048 &);

  int2048 &operator%=(const int2048 &);
  friend int2048 operator%(int2048, const int2048 &);

  friend std::istream &operator>>(std::istream &, int2048 &);
  friend std::ostream &operator<<(std::ostream &, const int2048 &);

  friend bool operator==(const int2048 &, const int2048 &);
  friend bool operator!=(const int2048 &, const int2048 &);
  friend bool operator<(const int2048 &, const int2048 &);
  friend bool operator>(const int2048 &, const int2048 &);
  friend bool operator<=(const int2048 &, const int2048 &);
  friend bool operator>=(const int2048 &, const int2048 &);
};

// Private helper functions
namespace {
    const int BASE = 1000000000; // 10^9 for digit compression
    const int BASE_DIGITS = 9;

    // Compare absolute values
    int compare_abs(const std::vector<int>& a, const std::vector<int>& b) {
        if (a.size() != b.size()) {
            return a.size() < b.size() ? -1 : 1;
        }
        for (int i = a.size() - 1; i >= 0; --i) {
            if (a[i] != b[i]) {
                return a[i] < b[i] ? -1 : 1;
            }
        }
        return 0;
    }

    // Remove leading zeros
    void remove_leading_zeros(std::vector<int>& v) {
        while (v.size() > 1 && v.back() == 0) {
            v.pop_back();
        }
    }

    // Add absolute values
    std::vector<int> add_abs(const std::vector<int>& a, const std::vector<int>& b) {
        std::vector<int> result;
        int carry = 0;
        size_t max_len = std::max(a.size(), b.size());
        result.reserve(max_len + 1);

        for (size_t i = 0; i < max_len || carry; ++i) {
            int sum = carry;
            if (i < a.size()) sum += a[i];
            if (i < b.size()) sum += b[i];
            carry = sum / BASE;
            result.push_back(sum % BASE);
        }

        return result;
    }

    // Subtract absolute values (a >= b)
    std::vector<int> subtract_abs(const std::vector<int>& a, const std::vector<int>& b) {
        std::vector<int> result;
        int borrow = 0;
        result.reserve(a.size());

        for (size_t i = 0; i < a.size(); ++i) {
            int diff = a[i] - borrow;
            if (i < b.size()) diff -= b[i];
            if (diff < 0) {
                diff += BASE;
                borrow = 1;
            } else {
                borrow = 0;
            }
            result.push_back(diff);
        }

        remove_leading_zeros(result);
        return result;
    }

    // Multiply absolute values using Karatsuba algorithm
    std::vector<int> multiply_abs(const std::vector<int>& a, const std::vector<int>& b) {
        if (a.empty() || b.empty()) return {0};
        if (a.size() == 1 && b.size() == 1) {
            long long result = (long long)a[0] * b[0];
            std::vector<int> res;
            if (result == 0) {
                return {0};
            }
            while (result > 0) {
                res.push_back(result % BASE);
                result /= BASE;
            }
            return res;
        }

        // For very small numbers, use naive multiplication
        if (a.size() < 32 || b.size() < 32) {
            std::vector<int> result(a.size() + b.size(), 0);
            for (size_t i = 0; i < a.size(); ++i) {
                long long carry = 0;
                for (size_t j = 0; j < b.size() || carry; ++j) {
                    long long prod = result[i + j] + carry;
                    if (j < b.size()) prod += (long long)a[i] * b[j];
                    carry = prod / BASE;
                    result[i + j] = prod % BASE;
                }
            }
            remove_leading_zeros(result);
            return result;
        }

        // Karatsuba algorithm
        size_t n = std::max(a.size(), b.size());
        size_t m = (n + 1) / 2;

        // Split numbers
        std::vector<int> a_low(a.begin(), a.begin() + std::min(m, a.size()));
        std::vector<int> a_high(a.begin() + std::min(m, a.size()), a.end());
        std::vector<int> b_low(b.begin(), b.begin() + std::min(m, b.size()));
        std::vector<int> b_high(b.begin() + std::min(m, b.size()), b.end());

        // Recursively compute three products
        std::vector<int> z0 = multiply_abs(a_low, b_low);
        std::vector<int> z2 = multiply_abs(a_high, b_high);

        // (a_low + a_high) * (b_low + b_high)
        std::vector<int> a_sum = add_abs(a_low, a_high);
        std::vector<int> b_sum = add_abs(b_low, b_high);
        std::vector<int> z1 = multiply_abs(a_sum, b_sum);
        z1 = subtract_abs(z1, z0);
        z1 = subtract_abs(z1, z2);

        // Combine results: z2 * BASE^(2*m) + z1 * BASE^m + z0
        std::vector<int> result;
        result.reserve(z0.size() + 2 * m);

        // Add z0
        result = z0;

        // Add z1 shifted by m
        if (!z1.empty() && !(z1.size() == 1 && z1[0] == 0)) {
            if (result.size() < m) {
                result.resize(m, 0);
            }
            std::vector<int> carry_vec;
            for (size_t i = 0; i < z1.size(); ++i) {
                if (result.size() <= m + i) {
                    result.resize(m + i + 1, 0);
                }
                long long sum = (long long)result[m + i] + z1[i];
                result[m + i] = sum % BASE;
                carry_vec.push_back(sum / BASE);
            }

            // Handle carries
            long long carry = 0;
            for (size_t i = 0; i < carry_vec.size(); ++i) {
                if (result.size() <= m + z1.size() + i) {
                    result.resize(m + z1.size() + i + 1, 0);
                }
                long long sum = (long long)result[m + z1.size() + i] + carry + carry_vec[i];
                result[m + z1.size() + i] = sum % BASE;
                carry = sum / BASE;
            }
            while (carry > 0) {
                if (result.size() <= m + z1.size() + carry_vec.size()) {
                    result.resize(m + z1.size() + carry_vec.size() + 1, 0);
                }
                long long sum = (long long)result[m + z1.size() + carry_vec.size()] + carry;
                result[m + z1.size() + carry_vec.size()] = sum % BASE;
                carry = sum / BASE;
            }
        }

        // Add z2 shifted by 2*m
        if (!z2.empty() && !(z2.size() == 1 && z2[0] == 0)) {
            size_t shift = 2 * m;
            if (result.size() < shift) {
                result.resize(shift, 0);
            }
            std::vector<int> carry_vec;
            for (size_t i = 0; i < z2.size(); ++i) {
                if (result.size() <= shift + i) {
                    result.resize(shift + i + 1, 0);
                }
                long long sum = (long long)result[shift + i] + z2[i];
                result[shift + i] = sum % BASE;
                carry_vec.push_back(sum / BASE);
            }

            // Handle carries
            long long carry = 0;
            for (size_t i = 0; i < carry_vec.size(); ++i) {
                if (result.size() <= shift + z2.size() + i) {
                    result.resize(shift + z2.size() + i + 1, 0);
                }
                long long sum = (long long)result[shift + z2.size() + i] + carry + carry_vec[i];
                result[shift + z2.size() + i] = sum % BASE;
                carry = sum / BASE;
            }
            while (carry > 0) {
                if (result.size() <= shift + z2.size() + carry_vec.size()) {
                    result.resize(shift + z2.size() + carry_vec.size() + 1, 0);
                }
                long long sum = (long long)result[shift + z2.size() + carry_vec.size()] + carry;
                result[shift + z2.size() + carry_vec.size()] = sum % BASE;
                carry = sum / BASE;
            }
        }

        remove_leading_zeros(result);
        return result;
    }

    // Division: returns quotient and remainder
    std::pair<std::vector<int>, std::vector<int>> divide_abs(
        const std::vector<int>& a, const std::vector<int>& b) {
        if (compare_abs(a, b) < 0) {
            return {{0}, a};
        }

        std::vector<int> quotient;
        std::vector<int> remainder;

        for (int i = a.size() - 1; i >= 0; --i) {
            remainder.insert(remainder.begin(), a[i]);
            remove_leading_zeros(remainder);

            int left = 0, right = BASE - 1;
            int q = 0;

            // Binary search for quotient digit
            while (left <= right) {
                int mid = (left + right) / 2;
                std::vector<int> temp = multiply_abs(b, {mid});

                if (compare_abs(temp, remainder) <= 0) {
                    q = mid;
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }

            quotient.push_back(q);
            if (q > 0) {
                std::vector<int> temp = multiply_abs(b, {q});
                remainder = subtract_abs(remainder, temp);
            }
        }

        std::reverse(quotient.begin(), quotient.end());
        remove_leading_zeros(quotient);
        remove_leading_zeros(remainder);

        return {quotient, remainder};
    }
}

// Constructors
int2048::int2048() : sign(1), data({0}) {}

int2048::int2048(long long val) : sign(1) {
    if (val < 0) {
        sign = -1;
        val = -val;
    }
    if (val == 0) {
        data = {0};
    } else {
        while (val > 0) {
            data.push_back(val % BASE);
            val /= BASE;
        }
    }
}

int2048::int2048(const std::string& s) : sign(1) {
    size_t start = 0;
    if (!s.empty() && s[0] == '-') {
        sign = -1;
        start = 1;
    } else if (!s.empty() && s[0] == '+') {
        start = 1;
    }

    // Remove leading zeros
    while (start < s.length() && s[start] == '0') {
        start++;
    }

    if (start >= s.length()) {
        sign = 1;
        data = {0};
        return;
    }

    for (int i = s.length(); i > (int)start; i -= BASE_DIGITS) {
        int left = std::max((int)start, i - BASE_DIGITS);
        std::string chunk = s.substr(left, i - left);
        data.push_back(std::stoi(chunk));
    }

    if (data.empty()) {
        data = {0};
    }
}

int2048::int2048(const int2048& other) : sign(other.sign), data(other.data) {}

// Basic operations
void int2048::read(const std::string& s) {
    *this = int2048(s);
}

void int2048::print() {
    if (sign == -1 && !(data.size() == 1 && data[0] == 0)) {
        std::cout << '-';
    }
    std::cout << data.back();
    for (int i = data.size() - 2; i >= 0; --i) {
        std::cout.width(BASE_DIGITS);
        std::cout.fill('0');
        std::cout << data[i];
    }
}

int2048& int2048::add(const int2048& other) {
    if (sign == other.sign) {
        data = add_abs(data, other.data);
    } else {
        int cmp = compare_abs(data, other.data);
        if (cmp >= 0) {
            data = subtract_abs(data, other.data);
        } else {
            data = subtract_abs(other.data, data);
            sign = -sign;
        }
    }
    return *this;
}

int2048 add(int2048 a, const int2048& b) {
    return a.add(b);
}

int2048& int2048::minus(const int2048& other) {
    int2048 temp = other;
    temp.sign = -temp.sign;
    return add(temp);
}

int2048 minus(int2048 a, const int2048& b) {
    return a.minus(b);
}

// Operator overloading
int2048 int2048::operator+() const {
    return *this;
}

int2048 int2048::operator-() const {
    int2048 result = *this;
    if (!(data.size() == 1 && data[0] == 0)) {
        result.sign = -sign;
    }
    return result;
}

int2048& int2048::operator=(const int2048& other) {
    if (this != &other) {
        sign = other.sign;
        data = other.data;
    }
    return *this;
}

int2048& int2048::operator+=(const int2048& other) {
    return add(other);
}

int2048 operator+(int2048 a, const int2048& b) {
    return a.add(b);
}

int2048& int2048::operator-=(const int2048& other) {
    return minus(other);
}

int2048 operator-(int2048 a, const int2048& b) {
    return a.minus(b);
}

int2048& int2048::operator*=(const int2048& other) {
    if (data.size() == 1 && data[0] == 0) {
        return *this;
    }
    if (other.data.size() == 1 && other.data[0] == 0) {
        data = {0};
        sign = 1;
        return *this;
    }

    sign *= other.sign;
    data = multiply_abs(data, other.data);
    return *this;
}

int2048 operator*(int2048 a, const int2048& b) {
    return a *= b;
}

int2048& int2048::operator/=(const int2048& other) {
    if (other.data.size() == 1 && other.data[0] == 0) {
        throw std::runtime_error("Division by zero");
    }

    if (data.size() == 1 && data[0] == 0) {
        return *this;
    }

    int original_sign = sign;
    int other_sign = other.sign;

    auto [quotient, remainder] = divide_abs(data, other.data);

    // Set initial sign and data
    sign = original_sign * other_sign;
    data = quotient;

    // Handle floor division: if signs are different and there's a remainder,
    // we need to make the quotient more negative (add 1 to absolute value)
    if (original_sign != other_sign && !remainder.empty() &&
        !(remainder.size() == 1 && remainder[0] == 0)) {
        // Add 1 to absolute value and ensure sign is negative
        data = add_abs(data, {1});
        sign = -1;
    }

    if (data.empty()) {
        data = {0};
        sign = 1;
    }

    return *this;
}

int2048 operator/(int2048 a, const int2048& b) {
    return a /= b;
}

int2048& int2048::operator%=(const int2048& other) {
    if (other.data.size() == 1 && other.data[0] == 0) {
        throw std::runtime_error("Modulo by zero");
    }

    if (data.size() == 1 && data[0] == 0) {
        return *this;
    }

    auto [quotient, remainder] = divide_abs(data, other.data);

    // Handle floor division remainder behavior
    if (sign != other.sign && !remainder.empty() &&
        !(remainder.size() == 1 && remainder[0] == 0)) {
        remainder = subtract_abs(other.data, remainder);
        sign = other.sign;
    } else {
        sign = sign;
    }

    data = remainder;

    if (data.empty()) {
        data = {0};
        sign = 1;
    }

    return *this;
}

int2048 operator%(int2048 a, const int2048& b) {
    return a %= b;
}

// Stream operators
std::istream& operator>>(std::istream& is, int2048& num) {
    std::string s;
    is >> s;
    num.read(s);
    return is;
}

std::ostream& operator<<(std::ostream& os, const int2048& num) {
    if (num.sign == -1 && !(num.data.size() == 1 && num.data[0] == 0)) {
        os << '-';
    }
    os << num.data.back();
    for (int i = num.data.size() - 2; i >= 0; --i) {
        char buf[10];
        sprintf(buf, "%09d", num.data[i]);
        os << buf;
    }
    return os;
}

// Comparison operators
bool operator==(const int2048& a, const int2048& b) {
    return a.sign == b.sign && a.data == b.data;
}

bool operator!=(const int2048& a, const int2048& b) {
    return !(a == b);
}

bool operator<(const int2048& a, const int2048& b) {
    if (a.sign != b.sign) {
        return a.sign < b.sign;
    }
    int cmp = compare_abs(a.data, b.data);
    return a.sign == 1 ? cmp < 0 : cmp > 0;
}

bool operator>(const int2048& a, const int2048& b) {
    return b < a;
}

bool operator<=(const int2048& a, const int2048& b) {
    return !(a > b);
}

bool operator>=(const int2048& a, const int2048& b) {
    return !(a < b);
}

} // namespace sjtu

#endif