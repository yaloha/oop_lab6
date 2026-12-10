#pragma once
#include <cstddef>
#include <cstdint>
#include <map>

#include "customer.h"

class CustomerTable {
    std::map<uint64_t, Customer> items_;

public:
    bool add(const Customer& customer);
    bool update(const Customer& customer);
    bool remove(uint64_t id);

    bool contains(uint64_t id) const { return items_.contains(id); }
    std::size_t size() const { return items_.size(); }

    const Customer* find(uint64_t id) const ;

    const std::map<uint64_t, Customer>& items() const { return items_; }

};
