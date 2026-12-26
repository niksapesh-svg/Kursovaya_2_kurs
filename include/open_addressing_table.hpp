#ifndef OPEN_ADDRESSING_TABLE_HPP
#define OPEN_ADDRESSING_TABLE_HPP

#include <string>
#include <memory>
#include <fstream>
#include "hash_functions.hpp"

using HashFunction = size_t (*)(const std::string&, size_t);

class OpenAddressingTable {
private:
    enum class SlotState {
        EMPTY,
        OCCUPIED,
        DELETED
    };

    struct Slot {
        std::string key;
        std::string value;
        SlotState state = SlotState::EMPTY;
    };

    std::unique_ptr<Slot[]> slots;
    size_t tableSize;
    size_t itemCount;
    HashFunction hashFunc;

public:
    OpenAddressingTable(size_t initialSize = 16, HashFunction func = fnv1aHash)
        : tableSize(initialSize), itemCount(0), hashFunc(func) {
        slots = std::make_unique<Slot[]>(tableSize);
    }

    size_t size() const {
        return itemCount;
    }

    double loadFactor() const {
        return static_cast<double>(itemCount) / static_cast<double>(tableSize);
    }

    bool insert(const std::string& key, const std::string& value) {
        if (itemCount >= tableSize) {
            return false;
        }

        size_t startIndex = hashFunc(key, tableSize);
        long long firstDeletedIndex = -1;

        for (size_t i = 0; i < tableSize; ++i) {
            size_t index = (startIndex + i) % tableSize;

            if (slots[index].state == SlotState::OCCUPIED) {
                if (slots[index].key == key) {
                    slots[index].value = value;
                    return true;
                }
            } else if (slots[index].state == SlotState::DELETED) {
                if (firstDeletedIndex == -1) {
                    firstDeletedIndex = static_cast<long long>(index);
                }
            } else {
                size_t insertIndex = (firstDeletedIndex != -1)
                                         ? static_cast<size_t>(firstDeletedIndex)
                                         : index;
                slots[insertIndex].key = key;
                slots[insertIndex].value = value;
                slots[insertIndex].state = SlotState::OCCUPIED;
                itemCount++;
                return true;
            }
        }

        if (firstDeletedIndex != -1) {
            size_t insertIndex = static_cast<size_t>(firstDeletedIndex);
            slots[insertIndex].key = key;
            slots[insertIndex].value = value;
            slots[insertIndex].state = SlotState::OCCUPIED;
            itemCount++;
            return true;
        }

        return false;
    }

    bool find(const std::string& key, std::string& resultValue) const {
        size_t startIndex = hashFunc(key, tableSize);

        for (size_t i = 0; i < tableSize; ++i) {
            size_t index = (startIndex + i) % tableSize;

            if (slots[index].state == SlotState::EMPTY) {
                return false;
            }
            if (slots[index].state == SlotState::OCCUPIED && slots[index].key == key) {
                resultValue = slots[index].value;
                return true;
            }
        }
        return false;
    }

    bool erase(const std::string& key) {
        size_t startIndex = hashFunc(key, tableSize);

        for (size_t i = 0; i < tableSize; ++i) {
            size_t index = (startIndex + i) % tableSize;

            if (slots[index].state == SlotState::EMPTY) {
                return false;
            }
            if (slots[index].state == SlotState::OCCUPIED && slots[index].key == key) {
                slots[index].state = SlotState::DELETED;
                slots[index].key.clear();
                slots[index].value.clear();
                itemCount--;
                return true;
            }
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
            if (slots[i].state == SlotState::OCCUPIED) {
                file << slots[i].key << "\n" << slots[i].value << "\n";
            }
        }
        return true;
    }

    bool loadFromFile(const std::string& fileName) {
        std::ifstream file(fileName);
        if (!file.is_open()) {
            return false;
        }

        slots = std::make_unique<Slot[]>(tableSize);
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