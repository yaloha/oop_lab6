#pragma once
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>

#include "order.h"

class OrderTable {
    std::map<uint64_t, std::unique_ptr<Order>> items_;

public:
    bool add(std::unique_ptr<Order> order);
    bool update(std::unique_ptr<Order> order);
    bool remove(uint64_t id);

    bool contains(const uint64_t id) const { return items_.contains(id); }
    std::size_t size() const { return items_.size(); }

    const Order* find(uint64_t id) const;

    const std::map<uint64_t, std::unique_ptr<Order>>& items() const { return items_; }
};
