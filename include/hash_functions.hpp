#ifndef HASH_FUNCTIONS_HPP
#define HASH_FUNCTIONS_HPP

#include <string>
#include <cstdint>

inline size_t polynomialHash(const std::string& key, size_t tableSize) {
    size_t hashValue = 0;
    const size_t multiplier = 31;

    for (char ch : key) {
        hashValue = hashValue * multiplier + static_cast<unsigned char>(ch);
    }
    return hashValue % tableSize;
}

inline size_t fnv1aHash(const std::string& key, size_t tableSize) {
    const uint64_t offsetBasis = 14695981039346656037ULL;
    const uint64_t fnvPrime = 1099511628211ULL;

    uint64_t hashValue = offsetBasis;
    for (char ch : key) {
        hashValue = hashValue ^ static_cast<unsigned char>(ch);
        hashValue = hashValue * fnvPrime;
    }
    return static_cast<size_t>(hashValue % tableSize);
}

inline size_t multiplicationHash(const std::string& key, size_t tableSize) {
    uint64_t numericKey = 0;
    for (char ch : key) {
        numericKey = numericKey * 131 + static_cast<unsigned char>(ch);
    }

    const double goldenRatio = 0.6180339887;
    double product = numericKey * goldenRatio;
    double fractionalPart = product - static_cast<uint64_t>(product);

    return static_cast<size_t>(tableSize * fractionalPart);
}

#endif