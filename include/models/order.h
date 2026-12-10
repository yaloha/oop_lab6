#pragma once
#include <string>
#include <category.h>
#include <cstdint>
#include <ostream>

class Order {
protected:
    static inline uint64_t next_id_ = 0;

    uint64_t id_ = 0;
    uint64_t customer_id_;
    const ICategory& category_;
    double base_price_;

public:
    Order(uint64_t id, uint64_t customer_id, const ICategory& category, double base_price);
    virtual ~Order() = default;

    static uint64_t current_next_id() { return next_id_; }

    uint64_t id() const { return id_; }
    uint64_t customer_id() const { return customer_id_; }
    const ICategory& category() const { return category_; }
    double base_price() const { return base_price_; }

    virtual std::string type() const = 0;
    virtual double total() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Order& order);
};

class OnlineOrder final : public Order {
    double delivery_cost_;
    double commission_rate_;

public:
    OnlineOrder(uint64_t id, uint64_t customer_id, const ICategory& category, double base_price,
                double delivery_cost, double commission_rate = 0.02);

    std::string type() const override;
    double total() const override;

    double delivery_cost() const { return delivery_cost_; }
    double commission_rate() const { return commission_rate_; }

};

class OfflineOrder final : public Order {
    std::string pickup_point_;
    int pickup_days_;

public:
    OfflineOrder(uint64_t id, uint64_t customer_id, const ICategory& category, double base_price,
                 std::string pickup_point, int pickup_days);

    std::string type() const override;
    double total() const override;

    const std::string& pickup_point() const { return pickup_point_; }
    int pickup_days() const { return pickup_days_; }

};
