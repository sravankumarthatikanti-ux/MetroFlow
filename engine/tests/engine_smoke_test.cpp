#include "metroflow/dsa/string_hash_table.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

namespace {

static_assert(!std::is_copy_constructible_v<metroflow::dsa::StringHashTable>);
static_assert(!std::is_copy_assignable_v<metroflow::dsa::StringHashTable>);
static_assert(std::is_nothrow_move_constructible_v<metroflow::dsa::StringHashTable>);
static_assert(std::is_nothrow_move_assignable_v<metroflow::dsa::StringHashTable>);

void require(const bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void run_smoke_test() {
    metroflow::dsa::StringHashTable table(1);
    require(table.empty(), "new table should be empty");
    require(table.bucket_count() == 1, "table should preserve its requested bucket count");

    require(table.insert("vehicle-01", "road-A"), "first insertion should add a key");
    require(table.insert("vehicle-02", "road-B"), "colliding insertion should add a key");
    require(table.size() == 2, "two distinct keys should be stored");
    require(table.contains("vehicle-01"), "first key should be found");
    require(table.find("vehicle-02") == std::optional<std::string>{"road-B"}, "second value should be retrievable");

    require(!table.insert("vehicle-01", "road-C"), "duplicate insertion should report an update");
    require(table.find("vehicle-01") == std::optional<std::string>{"road-C"}, "duplicate insertion should update the value");
    require(table.erase("vehicle-01"), "existing key should be erased");
    require(!table.contains("vehicle-01"), "erased key should no longer be found");
    require(table.contains("vehicle-02"), "erasing a collision-chain node should preserve other keys");
    require(!table.erase("missing"), "missing key should not be erased");

    metroflow::dsa::StringHashTable move_source(2);
    require(move_source.insert("vehicle-03", "road-D"), "move source should accept a key");
    metroflow::dsa::StringHashTable move_constructed(std::move(move_source));
    require(move_constructed.find("vehicle-03") == std::optional<std::string>{"road-D"}, "move construction should transfer owned nodes");

    metroflow::dsa::StringHashTable move_assigned(3);
    require(move_assigned.insert("old-key", "old-value"), "move target should accept an initial key");
    move_assigned = std::move(move_constructed);
    require(move_assigned.find("vehicle-03") == std::optional<std::string>{"road-D"}, "move assignment should transfer owned nodes");
    require(!move_assigned.contains("old-key"), "move assignment should release the previous target contents");

    bool rejected_zero_buckets = false;
    try {
        const metroflow::dsa::StringHashTable invalid_table(0);
        (void)invalid_table;
    } catch (const std::invalid_argument&) {
        rejected_zero_buckets = true;
    }
    require(rejected_zero_buckets, "zero bucket count should be rejected");
}

} // namespace

int main() {
    try {
        run_smoke_test();
        std::cout << "MetroFlow DSA smoke test passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "MetroFlow DSA smoke test failed: " << error.what() << '\n';
        return 1;
    }
}
