#pragma once
#include <string>

#include "order.h"

class ISearch {
public:
    virtual ~ISearch() = default;
    virtual bool matches(const Order& order) const = 0;
};

class ByPrice final : public ISearch {
    double min_t_;
    double max_t_;
public:
    ByPrice(double min_total, double max_total);

    bool matches(const Order& order) const override;
};

class ByCategory final : public ISearch {
    std::string category_;
public:
    explicit ByCategory(const std::string& category);
    bool matches(const Order& order) const override;
};
