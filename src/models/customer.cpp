#include "customer.h"

#include <stdexcept>
#include <ostream>

Customer::Customer(const std::string &name, const std::string &email, const double discount) : id_(++next_id_), name_(name), email_(email), \
                              discount_((1 >= discount) && (discount >= 0) ? discount : throw std::invalid_argument("discount must lie between 0 and 1")) {}

bool Customer::validate_email(const std::string& email) {
    const auto at = email.find('@');
    if (at == std::string::npos || at == 0 || at + 1 >= email.size()) {
        return false;
    }
    return email.find('@', at + 1) == std::string::npos;
}

Customer::Customer(const std::string &email) : Customer(validate_email(email) ? email : "", email, 0) {}

std::ostream &operator<<(std::ostream &os, const Customer &c) {
    os << c.id() << ' ' << c.name() << ' ' << c.email() << ' ' << c.discount();
    return os;
}

bool operator==(const Customer &a, const Customer &b) {
    return a.id() == b.id();
}