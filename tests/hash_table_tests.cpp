#include <gtest/gtest.h>
#include <string>
#include <cstdio>
#include "chaining_hash_table.hpp"
#include "open_addressing_table.hpp"

TEST(ChainingHashTableTest, InsertFindErase) {
    ChainingHashTable table(8, fnv1aHash);
    std::string value;

    table.insert("apple", "red");
    table.insert("banana", "yellow");
    EXPECT_EQ(table.size(), 2);

    EXPECT_TRUE(table.find("apple", value));
    EXPECT_EQ(value, "red");

    table.insert("apple", "green");
    EXPECT_TRUE(table.find("apple", value));
    EXPECT_EQ(value, "green");
    EXPECT_EQ(table.size(), 2);

    EXPECT_TRUE(table.erase("apple"));
    EXPECT_FALSE(table.find("apple", value));
    EXPECT_EQ(table.size(), 1);

    EXPECT_FALSE(table.erase("orange"));
}

TEST(ChainingHashTableTest, SaveAndLoadFile) {
    const std::string testFile = "test_chaining.txt";
    ChainingHashTable table1(8, polynomialHash);
    table1.insert("key1", "value1");
    table1.insert("key2", "value2");

    EXPECT_TRUE(table1.saveToFile(testFile));

    ChainingHashTable table2(8, polynomialHash);
    EXPECT_TRUE(table2.loadFromFile(testFile));
    EXPECT_EQ(table2.size(), 2);

    std::string value;
    EXPECT_TRUE(table2.find("key1", value));
    EXPECT_EQ(value, "value1");
    EXPECT_TRUE(table2.find("key2", value));
    EXPECT_EQ(value, "value2");

    std::remove(testFile.c_str());
}

TEST(OpenAddressingTableTest, InsertFindEraseAndCollisions) {
    OpenAddressingTable table(4, multiplicationHash);
    std::string value;

    EXPECT_TRUE(table.insert("one", "1"));
    EXPECT_TRUE(table.insert("two", "2"));
    EXPECT_TRUE(table.insert("three", "3"));
    EXPECT_EQ(table.size(), 3);

    EXPECT_TRUE(table.erase("two"));
    EXPECT_FALSE(table.find("two", value));
    EXPECT_TRUE(table.find("one", value));
    EXPECT_EQ(value, "1");
    EXPECT_TRUE(table.find("three", value));
    EXPECT_EQ(value, "3");
}

TEST(OpenAddressingTableTest, SaveAndLoadFile) {
    const std::string testFile = "test_open_addressing.txt";
    OpenAddressingTable table1(10, fnv1aHash);
    table1.insert("city", "Moscow");
    table1.insert("country", "Russia");

    EXPECT_TRUE(table1.saveToFile(testFile));

    OpenAddressingTable table2(10, fnv1aHash);
    EXPECT_TRUE(table2.loadFromFile(testFile));
    EXPECT_EQ(table2.size(), 2);

    std::string value;
    EXPECT_TRUE(table2.find("city", value));
    EXPECT_EQ(value, "Moscow");

    std::remove(testFile.c_str());
}