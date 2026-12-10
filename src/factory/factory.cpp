#include "factory.h"

#include <stdexcept>
#include <utility>

void TypeFactory::register_type(const std::string& name, Gen generator) {
    if (name.empty()) {
        throw std::invalid_argument("TypeFactory: type name must not be empty");
    }
    if (!generator) {
        throw std::invalid_argument("TypeFactory: generator must not be empty");
    }
    generators_.insert_or_assign(name, std::move(generator));
}



std::vector<std::string> TypeFactory::names() const {
    std::vector<std::string> res;
    res.reserve(generators_.size());
    for (const auto& [name, _] : generators_) {
        res.push_back(name);
    }
    return res;
}

std::unique_ptr<Order> TypeFactory::create(const std::string& name, const OrderParams& params, std::istream& in, std::ostream& out) const {
    const auto it = generators_.find(name);
    if (it == generators_.end()) {
        throw std::out_of_range("TypeFactory: unknown type '" + name + "'");
    }
    if (params.category == nullptr) {
        throw std::invalid_argument("TypeFactory: category must not be null");
    }
    return it->second(params, in, out);
}

void CriteriaFactory::register_criteria(const std::string& name, Gen generator) {
    if (name.empty()) {
        throw std::invalid_argument("CriteriaFactory: criteria name must not be empty");
    }
    if (!generator) {
        throw std::invalid_argument("CriteriaFactory: creator must not be empty");
    }
    generators_.insert_or_assign(name, std::move(generator));
}

std::vector<std::string> CriteriaFactory::names() const {
    std::vector<std::string> res;
    res.reserve(generators_.size());
    for (const auto& [name, _] : generators_) {
        res.push_back(name);
    }
    return res;
}

std::unique_ptr<ISearch> CriteriaFactory::create(const std::string& name, std::istream& in, std::ostream& out) const {
    const auto it = generators_.find(name);
    if (it == generators_.end()) {
        throw std::out_of_range("CriteriaFactory: unknown criteria '" + name + "'");
    }
    return it->second(in, out);
}
