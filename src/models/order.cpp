#include "order.h"

#include <ostream>
#include <stdexcept>

Order::Order(const uint64_t id, const uint64_t customer_id, const ICategory& category, const double base_price)
    : id_(id), customer_id_(customer_id), category_(category), base_price_(base_price) {
    if (base_price < 0.0) {
        throw std::invalid_argument("Order: base price must be >= 0");
    }
}

OnlineOrder::OnlineOrder(const uint64_t id, const uint64_t customer_id, const ICategory& category,
        const double base_price, const double delivery_cost, const double commission_rate)
    : Order(id, customer_id, category, base_price),
      delivery_cost_(delivery_cost), commission_rate_(commission_rate) {
    if (delivery_cost < 0.0) {
        throw std::invalid_argument("OnlineOrder: delivery cost must be >= 0");
    }
    if (commission_rate < 0.0) {
        throw std::invalid_argument("OnlineOrder: commission rate must be >= 0");
    }
}

std::string OnlineOrder::type() const {
    return "online";
}

double OnlineOrder::total() const {
    const double goods = category_.apply_category_rules(base_price_);
    return goods * (1.0 + commission_rate_) + delivery_cost_;
}

OfflineOrder::OfflineOrder(const uint64_t id, const uint64_t customer_id, const ICategory& category,
                           const double base_price, std::string pickup_point, const int pickup_days)
    : Order(id, customer_id, category, base_price),
      pickup_point_(pickup_point), pickup_days_(pickup_days) {
    if (pickup_days < 0) {
        throw std::invalid_argument("OfflineOrder: pickup days must be >= 0");
    }
}

std::string OfflineOrder::type() const {
    return "offline";
}

double OfflineOrder::total() const {
    return category_.apply_category_rules(base_price_);
}

std::ostream& operator<<(std::ostream& os, const Order& order) {
    os << order.type() << ' ' << order.id() << ' ' << order.customer_id() << ' '
       << order.category().name() << ' ' << order.base_price() << ' ' << order.total();
    return os;
}
