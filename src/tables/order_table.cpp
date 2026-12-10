#include "order_table.h"

#include <utility>

bool OrderTable::add(std::unique_ptr<Order> order) {
    if (order == nullptr) {
        return false;
    }
    const uint64_t id = order->id();
    return items_.try_emplace(id, std::move(order)).second;
}

bool OrderTable::update(std::unique_ptr<Order> order) {
    if (order == nullptr) {
        return false;
    }
    const auto it = items_.find(order->id());
    if (it == items_.end()) {
        return false;
    }
    it->second = std::move(order);
    return true;
}

bool OrderTable::remove(const uint64_t id) {
    return items_.erase(id) > 0;
}

const Order* OrderTable::find(const uint64_t id) const {
    const auto it = items_.find(id);
    return it == items_.end() ? nullptr : it->second.get();
}
