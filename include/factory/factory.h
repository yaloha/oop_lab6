#pragma once
#include <functional>
#include <iosfwd>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "category.h"
#include "order.h"
#include "search.h"

struct OrderParams {
    uint64_t id = 0;
    uint64_t customer_id = 0;
    const ICategory* category = nullptr;
    double base_price = 0.0;
};

class TypeFactory {
public:
    using Gen = std::function<std::unique_ptr<Order>(const OrderParams&, std::istream&, std::ostream&)>;

    void register_type(const std::string& name, Gen generator);

    bool contains(const std::string& name) const { return generators_.contains(name); }
    std::vector<std::string> names() const;

    std::unique_ptr<Order> create(const std::string& name, const OrderParams& params, std::istream& in, std::ostream& out) const;
private:
    std::map<std::string, Gen> generators_;
};

class CriteriaFactory {
public:
    using Gen = std::function<std::unique_ptr<ISearch>(std::istream&, std::ostream&)>;

    void register_criteria(const std::string& name, Gen generator);

    bool contains(const std::string& name) const { return generators_.contains(name); }
    std::vector<std::string> names() const;

    std::unique_ptr<ISearch> create(const std::string& name, std::istream& in, std::ostream& out) const;

private:
    std::map<std::string, Gen> generators_;
};
