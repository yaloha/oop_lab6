#include "product_table.h"

bool ProductTable::add(const Product& product) {
    return items_.try_emplace(product.id(), product).second;
}

bool ProductTable::update(const Product& product) {
    const auto it = items_.find(product.id());
    if (it == items_.end()) {
        return false;
    }
    it->second = product;
    return true;
}

bool ProductTable::remove(const uint64_t id) {
    return items_.erase(id) > 0;
}

const Product* ProductTable::find(const uint64_t id) const {
    const auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}
