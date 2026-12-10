#pragma once
#include <string>

class ICategory {
public:
    virtual ~ICategory() = default;
    virtual std::string name() const = 0;
    virtual double apply_category_rules(double price) const = 0;
};

class TechCategory final : public ICategory {
public:
    std::string name() const override {return "tech"; }
    double apply_category_rules(double price) const override {
        return price * 1.8; //tech prices in ai era...
    }
};

class HomeCategory final : public ICategory {
public:
    std::string name() const override { return "home"; }
    double apply_category_rules(double price) const override{
        return price * 2.5; //home prices in moscow...
    }
};

class BooksCategory final : public ICategory {
public:
    std::string name() const override { return "books"; }
    double apply_category_rules(double price) const override{
        return price * 0.2; //book prices in 5 years no books after that...
    }
};
