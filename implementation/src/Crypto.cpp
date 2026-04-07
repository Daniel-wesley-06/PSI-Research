#include "Crypto.hpp"
#include <random>
#include <iostream>

const uint64 Crypto::P = 2305843009213693907ULL; 
const uint64 Crypto::N = 2305843009213693908ULL; 
const uint64 Crypto::A = 0; 
const uint64 Crypto::B = 1; 

uint64 Crypto::modAdd(uint64 a, uint64 b) {
    uint64 sum = a + b;
    return (sum >= P || sum < a) ? sum - P : sum;
}

uint64 Crypto::modSub(uint64 a, uint64 b) {
    return (a >= b) ? a - b : P - (b - a);
}

uint64 Crypto::modMul(uint64 a, uint64 b) {
    uint64 res = 0;
    a %= P;
    while (b > 0) {
        if (b & 1) res = modAdd(res, a);
        a = modAdd(a, a);
        b >>= 1;
    }
    return res;
}

uint64 Crypto::modExp(uint64 base, uint64 exp) {
    uint64 res = 1;
    base %= P;
    while (exp > 0) {
        if (exp % 2 == 1) res = modMul(res, base);
        base = modMul(base, base);
        exp /= 2;
    }
    return res;
}

static uint64 modMul_m(uint64 a, uint64 b, uint64 m) {
    uint64 res = 0;
    a %= m;
    while (b > 0) {
        if (b & 1) {
            uint64 sum = res + a;
            res = (sum >= m || sum < res) ? sum - m : sum;
        }
        uint64 sum2 = a + a;
        a = (sum2 >= m || sum2 < a) ? sum2 - m : sum2;
        b >>= 1;
    }
    return res;
}

uint64 Crypto::modInverse(uint64 a, uint64 m) {
    uint64 m0 = m;
    uint64 x0 = 0, x1 = 1;
    if (m == 1) return 0;
    a %= m0;
    while (a > 1) {
        if(m == 0) return 0; 
        uint64 q = a / m;
        uint64 t_m = m;
        m = a % m;
        a = t_m;
        
        uint64 t_x0 = x0;
        uint64 qx0 = modMul_m(q, x0, m0);
        if (x1 >= qx0) {
            x0 = x1 - qx0;
        } else {
            x0 = m0 - (qx0 - x1);
        }
        x1 = t_x0;
    }
    return x1;
}

ECPoint Crypto::pointAdd(const ECPoint& p1, const ECPoint& p2) {
    if (p1.is_infinity) return p2;
    if (p2.is_infinity) return p1;
    
    if (p1.x == p2.x) {
        if (p1.y != p2.y || p1.y == 0) return {0, 0, true};
        return pointDouble(p1);
    }
    
    uint64 num = modSub(p2.y, p1.y);
    uint64 den = modInverse(modSub(p2.x, p1.x), P);
    if(den == 0) return {0, 0, true};
    uint64 m = modMul(num, den);
    
    uint64 m_sq = modMul(m, m);
    uint64 x3 = modSub(modSub(m_sq, p1.x), p2.x);
    uint64 y3 = modSub(modMul(m, modSub(p1.x, x3)), p1.y);
    
    return {x3, y3, false};
}

ECPoint Crypto::pointDouble(const ECPoint& p) {
    if (p.is_infinity || p.y == 0) return {0, 0, true};
    
    uint64 num = modAdd(modMul(3, modMul(p.x, p.x)), A);
    uint64 den = modInverse(modMul(2, p.y), P);
    if(den == 0) return {0, 0, true};
    uint64 m = modMul(num, den);
    
    uint64 m_sq = modMul(m, m);
    uint64 x3 = modSub(modSub(m_sq, p.x), p.x);
    uint64 y3 = modSub(modMul(m, modSub(p.x, x3)), p.y);
    
    return {x3, y3, false};
}

ECPoint Crypto::pointMultiply(const ECPoint& p, uint64 scalar) {
    ECPoint r = {0, 0, true};
    ECPoint base = p;
    
    while (scalar > 0) {
        if (scalar & 1) {
            r = pointAdd(r, base);
        }
        base = pointDouble(base);
        scalar >>= 1;
    }
    return r;
}

static int legendre(uint64 a, uint64 p) {
    uint64 res = Crypto::modExp(a, (p - 1) / 2);
    if (res == 1) return 1;
    if (res == p - 1) return -1;
    return 0;
}

ECPoint Crypto::hashToCurve(const std::string& element) {
    std::hash<std::string> hasher;
    uint64 x = hasher(element) % P;
    
    while (true) {
        uint64 rhs = modAdd(modMul(x, modMul(x, x)), modAdd(modMul(A, x), B));
        if (rhs != 0 && legendre(rhs, P) == 1) {
            uint64 y = modExp(rhs, (P + 1) / 4);
            return {x, y, false};
        }
        x = (x + 1) % P;
    }
}

uint64 Crypto::gcd(uint64 a, uint64 b) {
    while (b) {
        uint64 temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

uint64 Crypto::randomScalar() {
    static std::random_device rd;
    static std::mt19937_64 gen(rd());
    std::uniform_int_distribution<uint64> dis(1, N - 1);
    while (true) {
        uint64 r = dis(gen);
        if (gcd(r, N) == 1) return r;
    }
}
