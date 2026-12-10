#pragma once
#include <cstdint>
#include <ostream>
#include <string>

class Product {
    static inline uint64_t next_id_ = 0;

    uint64_t id_ = 0;
    std::string name_;
    std::string category_;
    double price_ = 0.0;
    int stock_ = 0;

public:
    Product() = delete;
    ~Product() = default;

    Product(const std::string &name, const std::string &category, double price, int stock);

    static uint64_t current_next_id() { return next_id_; }

    const std::string &name() const { return name_; }
    const std::string &category() const { return category_; }
    double price() const { return price_; }
    int stock() const { return stock_; }
    uint64_t id() const { return id_; }

    friend std::ostream &operator<<(std::ostream &os, const Product &p);
    friend bool operator==(const Product &a, const Product &b);
};
