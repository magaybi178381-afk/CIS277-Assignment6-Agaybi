#include "RoomDictionary.h"

RoomDictionary::RoomDictionary(std::size_t bucketCount)
    : buckets_(bucketCount), entryCount_(0) {}

std::size_t RoomDictionary::bucketIndex(unsigned key) const {
    return key % bucketCount();
}

bool RoomDictionary::put(unsigned key, const std::string& value) {
    auto& chain = buckets_[bucketIndex(key)];
    for (auto& entry : chain) {
        if (entry.first == key) {
            entry.second = value;
            return false;
        }
    }
    chain.emplace_back(key, value); // new key (possibly a collision): append
    ++entryCount_;
    return true;
}

std::optional<std::string> RoomDictionary::find(unsigned key) const {
    const auto& chain = buckets_[bucketIndex(key)];  // only the home bucket
    for (const auto& entry : chain) {
        if (entry.first == key) return entry.second;
    }
    return std::nullopt;
}

bool RoomDictionary::erase(unsigned key) {
    auto& chain = buckets_[bucketIndex(key)];
    for (auto it = chain.begin(); it != chain.end(); ++it) {
        if (it->first == key) {
            chain.erase(it);
            --entryCount_;
            return true;
        }
    }
    return false;
}

std::size_t RoomDictionary::size() const { return entryCount_; }

std::size_t RoomDictionary::bucketCount() const { return buckets_.size(); }
