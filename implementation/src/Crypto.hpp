#pragma once
#include <stdint.h>
#include <string>
#include <vector>

typedef unsigned long long uint64;

struct ECPoint {
    uint64 x;
    uint64 y;
    bool is_infinity;

    bool operator==(const ECPoint& other) const {
        if (is_infinity && other.is_infinity) return true;
        return x == other.x && y == other.y && is_infinity == other.is_infinity;
    }
    
    bool operator<(const ECPoint& other) const {
        if (is_infinity != other.is_infinity) return is_infinity;
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
};

class Crypto {
public:
    static const uint64 P;
    static const uint64 N; // Curve order
    
    static const uint64 A;
    static const uint64 B;

    static uint64 modAdd(uint64 a, uint64 b);
    static uint64 modSub(uint64 a, uint64 b);
    static uint64 modMul(uint64 a, uint64 b);
    static uint64 modExp(uint64 base, uint64 exp);
    
    // Exteded Euclidean Algorithm for Modular Inverse (works for composites)
    static uint64 modInverse(uint64 a, uint64 m);

    static ECPoint pointAdd(const ECPoint& p1, const ECPoint& p2);
    static ECPoint pointDouble(const ECPoint& p);
    static ECPoint pointMultiply(const ECPoint& p, uint64 scalar);

    static ECPoint hashToCurve(const std::string& element);

    static uint64 gcd(uint64 a, uint64 b);
    static uint64 randomScalar();
};
