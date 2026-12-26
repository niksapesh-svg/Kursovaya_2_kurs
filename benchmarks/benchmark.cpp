#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include "hash_functions.hpp"
#include "chaining_hash_table.hpp"
#include "open_addressing_table.hpp"

using Clock = std::chrono::high_resolution_clock;

void runBenchmark(size_t tableSize, double loadFactor, const std::string& funcName, HashFunction func) {
    size_t elementCount = static_cast<size_t>(tableSize * loadFactor);

    std::vector<std::string> keys;
    keys.reserve(elementCount);
    for (size_t i = 0; i < elementCount; ++i) {
        keys.push_back("user_key_" + std::to_string(i));
    }

    std::string tempValue;

    ChainingHashTable chainingTable(tableSize, func);
    auto start = Clock::now();
    for (size_t i = 0; i < elementCount; ++i) {
        chainingTable.insert(keys[i], "value");
    }
    auto end = Clock::now();
    double chainInsertMs = std::chrono::duration<double, std::milli>(end - start).count();

    start = Clock::now();
    for (size_t i = 0; i < elementCount; ++i) {
        chainingTable.find(keys[i], tempValue);
    }
    end = Clock::now();
    double chainFindMs = std::chrono::duration<double, std::milli>(end - start).count();

    start = Clock::now();
    for (size_t i = 0; i < elementCount; ++i) {
        chainingTable.erase(keys[i]);
    }
    end = Clock::now();
    double chainEraseMs = std::chrono::duration<double, std::milli>(end - start).count();

    OpenAddressingTable openTable(tableSize, func);
    start = Clock::now();
    for (size_t i = 0; i < elementCount; ++i) {
        openTable.insert(keys[i], "value");
    }
    end = Clock::now();
    double openInsertMs = std::chrono::duration<double, std::milli>(end - start).count();

    start = Clock::now();
    for (size_t i = 0; i < elementCount; ++i) {
        openTable.find(keys[i], tempValue);
    }
    end = Clock::now();
    double openFindMs = std::chrono::duration<double, std::milli>(end - start).count();

    start = Clock::now();
    for (size_t i = 0; i < elementCount; ++i) {
        openTable.erase(keys[i]);
    }
    end = Clock::now();
    double openEraseMs = std::chrono::duration<double, std::milli>(end - start).count();

    std::cout << "Load Factor: " << loadFactor << " | Hash: " << funcName << "\n";
    std::cout << "  Chaining        -> Insert: " << chainInsertMs << " ms, Find: " << chainFindMs << " ms, Erase: " << chainEraseMs << " ms\n";
    std::cout << "  Open Addressing -> Insert: " << openInsertMs  << " ms, Find: " << openFindMs  << " ms, Erase: " << openEraseMs  << " ms\n";
    std::cout << "------------------------------------------------------------\n";
}

int main() {
    const size_t tableSize = 100003;
    std::vector<double> loadFactors = {0.5, 0.75, 0.90, 0.95};

    for (double lf : loadFactors) {
        runBenchmark(tableSize, lf, "Polynomial", polynomialHash);
        runBenchmark(tableSize, lf, "FNV-1a", fnv1aHash);
        runBenchmark(tableSize, lf, "Multiplication", multiplicationHash);
    }

    return 0;
}