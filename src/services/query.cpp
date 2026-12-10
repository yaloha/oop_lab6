#include "query.h"

#include <algorithm>
#include <numeric>

std::vector<const Order*> QueryService::select(const ISearch& criteria) const {
    std::vector<const Order*> res;
    for (const auto& entry : table_.items()) {
        if (criteria.matches(*entry.second)) {
            res.push_back(entry.second.get());
        }
    }
    return res;
}

std::size_t QueryService::count(const ISearch& criteria) const {
    std::size_t total = 0;
    for (const auto& entry : table_.items()) {
        if (criteria.matches(*entry.second)) {
            ++total;
        }
    }
    return total;
}

double QueryService::sum_totals() const {
    double sum = 0.0;
    for (const auto& [id, order] : table_.items()) {
        sum += order->total();
    }
    return sum;
}


double QueryService::average_total() const {
    if (table_.items().size() == 0) {
        return 0.0;
    }
    return sum_totals() / table_.items().size();
}

std::vector<const Order*> QueryService::top_by_total(const std::size_t n) const {
    std::vector<const Order*> o;
    o.reserve(table_.items().size());
    for (const auto& entry : table_.items()) {
        o.push_back(entry.second.get());
    }
    std::sort(o.begin(), o.end(), [](const Order* l, const Order* r) {
        return l->total() > r->total();
    });
    if (o.size() > n) {
        o.resize(n);
    }
    return o;
}
