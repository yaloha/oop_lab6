#include "product.h"

#include <stdexcept>

Product::Product(const std::string &name, const std::string &category, const double price, const int stock)
    : id_(++next_id_), name_(name), category_(category), price_(price), stock_(stock) {
    if (price < 0.0) {
        throw std::invalid_argument("Product: price must be >= 0");
    }
    if (stock < 0) {
        throw std::invalid_argument("Product: stock must be >= 0");
    }
    if (name.empty()) {
        throw std::invalid_argument("Product: name must not be empty");
    }
}

std::ostream &operator<<(std::ostream &os, const Product &p) {
    os << p.id() << ' ' << p.name() << ' ' << p.category() << ' ' << p.price() << ' ' << p.stock();
    return os;
}

bool operator==(const Product &a, const Product &b) {
    return a.id() == b.id();
}
