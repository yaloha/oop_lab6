#pragma once
#include <cstddef>
#include <vector>

#include "order_table.h"
#include "search.h"

class QueryService {
public:
    explicit QueryService(const OrderTable& table) : table_(table) {}

    std::vector<const Order*> select(const ISearch& criteria) const;
    std::size_t count(const ISearch& criteria) const;

    double sum_totals() const;
    double average_total() const;

    std::vector<const Order*> top_by_total(std::size_t n) const;

private:
    const OrderTable& table_;
};
