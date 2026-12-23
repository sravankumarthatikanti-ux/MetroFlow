#include "metroflow/dsa/string_hash_table.hpp"

#include <gtest/gtest.h>

namespace metroflow::dsa {

TEST(StringHashTableTest, InsertsFindsUpdatesAndErasesKeys) {
    StringHashTable table(1);

    EXPECT_TRUE(table.insert("vehicle-01", "road-A"));
    EXPECT_TRUE(table.insert("vehicle-02", "road-B"));
    EXPECT_EQ(table.find("vehicle-02"), "road-B");
    EXPECT_FALSE(table.insert("vehicle-01", "road-C"));
    EXPECT_EQ(table.find("vehicle-01"), "road-C");
    EXPECT_TRUE(table.erase("vehicle-01"));
    EXPECT_FALSE(table.contains("vehicle-01"));
    EXPECT_TRUE(table.contains("vehicle-02"));
}

} // namespace metroflow::dsa
