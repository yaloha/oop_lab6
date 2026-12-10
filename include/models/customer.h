#pragma once
#include <string>
#include <cstdint>

class Customer {
    static inline uint64_t next_id_ = 0;

    uint64_t id_ = 0;
    std::string name_;
    std::string email_;
    double discount_ = 0.0;

public:
    static bool validate_email(const std::string &email);

    Customer() = delete;
    ~Customer() = default;
    Customer(const std::string &name, const std::string &email, double discount);
    Customer(const std::string &name, const std::string &email) : Customer(name, email, 0) {}
    explicit Customer(const std::string &email);

    static uint64_t current_next_id(){ return next_id_; }

    const std::string& name() const { return name_; }

    const std::string& email() const { return email_; }

    uint64_t id() const { return id_; }

    double discount() const { return discount_; }

    friend std::ostream& operator<<(std::ostream& os, const Customer& c);
    friend bool operator==(const Customer& a, const Customer& b);

};


