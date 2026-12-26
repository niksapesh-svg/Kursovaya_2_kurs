#ifndef CHAINING_HASH_TABLE_HPP
#define CHAINING_HASH_TABLE_HPP

#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include "hash_functions.hpp"

using HashFunction = size_t (*)(const std::string&, size_t);

class ChainingHashTable {
private:
    struct Node {
        std::string key;
        std::string value;
        std::unique_ptr<Node> next;

        Node(const std::string& k, const std::string& v)
            : key(k), value(v), next(nullptr) {}
    };

    std::vector<std::unique_ptr<Node>> buckets;
    size_t tableSize;
    size_t itemCount;
    HashFunction hashFunc;

public:
    ChainingHashTable(size_t initialSize = 16, HashFunction func = fnv1aHash)
        : tableSize(initialSize), itemCount(0), hashFunc(func) {
        buckets.resize(tableSize);
    }

    size_t size() const {
        return itemCount;
    }

    double loadFactor() const {
        return static_cast<double>(itemCount) / static_cast<double>(tableSize);
    }

    void insert(const std::string& key, const std::string& value) {
        size_t index = hashFunc(key, tableSize);
        Node* current = buckets[index].get();

        while (current != nullptr) {
            if (current->key == key) {
                current->value = value;
                return;
            }
            current = current->next.get();
        }

        std::unique_ptr<Node> newNode = std::make_unique<Node>(key, value);
        newNode->next = std::move(buckets[index]);
        buckets[index] = std::move(newNode);
        itemCount++;
    }

    bool find(const std::string& key, std::string& resultValue) const {
        size_t index = hashFunc(key, tableSize);
        Node* current = buckets[index].get();

        while (current != nullptr) {
            if (current->key == key) {
                resultValue = current->value;
                return true;
            }
            current = current->next.get();
        }
        return false;
    }

    bool erase(const std::string& key) {
        size_t index = hashFunc(key, tableSize);
        Node* current = buckets[index].get();
        Node* previous = nullptr;

        while (current != nullptr) {
            if (current->key == key) {
                if (previous == nullptr) {
                    buckets[index] = std::move(current->next);
                } else {
                    previous->next = std::move(current->next);
                }
                itemCount--;
                return true;
            }
            previous = current;
            current = current->next.get();
        }
        return false;
    }

    bool saveToFile(const std::string& fileName) const {
        std::ofstream file(fileName);
        if (!file.is_open()) {
            return false;
        }

        file << itemCount << "\n";

        for (size_t i = 0; i < tableSize; ++i) {
            Node* current = buckets[i].get();
            while (current != nullptr) {
                file << current->key << "\n" << current->value << "\n";
                current = current->next.get();
            }
        }
        return true;
    }

    bool loadFromFile(const std::string& fileName) {
        std::ifstream file(fileName);
        if (!file.is_open()) {
            return false;
        }

        buckets.clear();
        buckets.resize(tableSize);
        itemCount = 0;

        size_t count = 0;
        if (!(file >> count)) {
            return false;
        }

        std::string dummy;
        std::getline(file, dummy);

        std::string key;
        std::string value;
        for (size_t i = 0; i < count; ++i) {
            if (std::getline(file, key) && std::getline(file, value)) {
                insert(key, value);
            } else {
                return false;
            }
        }
        return true;
    }
};

#endif