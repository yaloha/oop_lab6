#include "search.h"

#include <stdexcept>
#include <utility>

ByPrice::ByPrice(const double min_total, const double max_total)
    : min_t_(min_total), max_t_(max_total) {
    if (min_total > max_total) {
        throw std::invalid_argument("ByPrice: min_total must be <= max_total");
    }
    if (min_total < 0.0) {
        throw std::invalid_argument("ByPrice: min_total must be >= 0");
    }
}

bool ByPrice::matches(const Order& order) const {
    const double total = order.total();
    return (min_t_ <= total) && (total <= max_t_);
}

ByCategory::ByCategory(const std::string& category) : category_(category) {
    if (category_.empty()) {
        throw std::invalid_argument("ByCategory: category name must not be empty");
    }
}

bool ByCategory::matches(const Order& order) const {
    return order.category().name() == category_;
}
