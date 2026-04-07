#include <iostream>
#include <cstdint>

bool is_prime(uint64_t n) {
    if (n % 2 == 0) return false;
    for (uint64_t i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    uint64_t p = 2305843009213693951ull; // 2^61 - 1
    while (p > 0) {
        if (p % 3 == 2 && is_prime(p)) {
            std::cout << p << std::endl;
            break;
        }
        p -= 2;
    }
    return 0;
}
