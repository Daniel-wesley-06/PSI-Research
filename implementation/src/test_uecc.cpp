#include <iostream>
#include "uECC.h"

int main() {
    std::cout << "Testing uECC size: " << uECC_curve_public_key_size(uECC_secp256r1()) << std::endl;
    return 0;
}
