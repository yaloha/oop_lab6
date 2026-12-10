#include "customer_table.h"

bool CustomerTable::add(const Customer& customer) {
    return items_.try_emplace(customer.id(), customer).second;
}

bool CustomerTable::update(const Customer& customer) {
    const auto it = items_.find(customer.id());
    if (it == items_.end()) {
        return false;
    }
    it->second = customer;
    return true;
}

bool CustomerTable::remove(const uint64_t id) {
    return items_.erase(id) > 0;
}

const Customer* CustomerTable::find(const uint64_t id) const {
    const auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}
