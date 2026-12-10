#pragma once
#include <cstddef>
#include <cstdint>
#include <map>

#include "product.h"

class ProductTable {
    std::map<uint64_t, Product> items_;

public:
    bool add(const Product& product);
    bool update(const Product& product);
    bool remove(uint64_t id);

    bool contains(const uint64_t id) const { return items_.contains(id); }
    std::size_t size() const { return items_.size(); }

    const Product* find(uint64_t id) const;

    const std::map<uint64_t, Product>& items() const { return items_; }
};
