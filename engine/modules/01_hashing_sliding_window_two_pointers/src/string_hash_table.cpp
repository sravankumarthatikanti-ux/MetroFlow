#include "metroflow/dsa/string_hash_table.hpp"

#include <stdexcept>
#include <utility>

namespace metroflow::dsa {

struct StringHashTable::Node {
    std::string key;
    std::string value;
    std::unique_ptr<Node> next;
};

StringHashTable::~StringHashTable() = default;

StringHashTable::StringHashTable(StringHashTable&&) noexcept = default;

StringHashTable& StringHashTable::operator=(StringHashTable&&) noexcept = default;

StringHashTable::StringHashTable(const std::size_t bucket_count)
    : buckets_(bucket_count) {
    if (bucket_count == 0) {
        throw std::invalid_argument("StringHashTable requires at least one bucket");
    }
}

bool StringHashTable::insert(std::string key, std::string value) {
    const auto bucket_index = index_for(key);
    for (Node* node = buckets_[bucket_index].get(); node != nullptr; node = node->next.get()) {
        if (node->key == key) {
            node->value = std::move(value);
            return false;
        }
    }

    auto node = std::make_unique<Node>();
    node->key = std::move(key);
    node->value = std::move(value);
    node->next = std::move(buckets_[bucket_index]);
    buckets_[bucket_index] = std::move(node);
    ++size_;
    return true;
}

bool StringHashTable::erase(const std::string_view key) {
    const auto bucket_index = index_for(key);
    auto* link = &buckets_[bucket_index];

    while (*link != nullptr) {
        if ((*link)->key == key) {
            auto removed = std::move(*link);
            *link = std::move(removed->next);
            --size_;
            return true;
        }
        link = &((*link)->next);
    }

    return false;
}

bool StringHashTable::contains(const std::string_view key) const noexcept {
    const auto bucket_index = index_for(key);
    for (const Node* node = buckets_[bucket_index].get(); node != nullptr; node = node->next.get()) {
        if (node->key == key) {
            return true;
        }
    }
    return false;
}

std::optional<std::string> StringHashTable::find(const std::string_view key) const {
    const auto bucket_index = index_for(key);
    for (const Node* node = buckets_[bucket_index].get(); node != nullptr; node = node->next.get()) {
        if (node->key == key) {
            return node->value;
        }
    }
    return std::nullopt;
}

std::size_t StringHashTable::size() const noexcept {
    return size_;
}

bool StringHashTable::empty() const noexcept {
    return size_ == 0;
}

std::size_t StringHashTable::bucket_count() const noexcept {
    return buckets_.size();
}

std::uint64_t StringHashTable::hash_key(const std::string_view key) noexcept {
    constexpr std::uint64_t offset_basis = 14695981039346656037ULL;
    constexpr std::uint64_t prime = 1099511628211ULL;

    auto hash = offset_basis;
    for (const unsigned char character : key) {
        hash ^= character;
        hash *= prime;
    }
    return hash;
}

std::size_t StringHashTable::index_for(const std::string_view key) const noexcept {
    return static_cast<std::size_t>(hash_key(key) % buckets_.size());
}

} // namespace metroflow::dsa
