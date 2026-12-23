#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace metroflow::dsa {

class StringHashTable final {
public:
    explicit StringHashTable(std::size_t bucket_count = 16);
    ~StringHashTable();

    StringHashTable(const StringHashTable&) = delete;
    StringHashTable& operator=(const StringHashTable&) = delete;
    StringHashTable(StringHashTable&&) noexcept;
    StringHashTable& operator=(StringHashTable&&) noexcept;

    // Returns true when a new key is added; an existing key's value is updated.
    [[nodiscard]] bool insert(std::string key, std::string value);
    [[nodiscard]] bool erase(std::string_view key);
    [[nodiscard]] bool contains(std::string_view key) const noexcept;
    [[nodiscard]] std::optional<std::string> find(std::string_view key) const;

    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] std::size_t bucket_count() const noexcept;
    [[nodiscard]] static std::uint64_t hash_key(std::string_view key) noexcept;

private:
    struct Node;

    [[nodiscard]] std::size_t index_for(std::string_view key) const noexcept;

    std::vector<std::unique_ptr<Node>> buckets_;
    std::size_t size_{0};
};

} // namespace metroflow::dsa
