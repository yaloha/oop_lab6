#include <cstdint>
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "category.h"
#include "customer.h"
#include "customer_table.h"
#include "factory.h"
#include "menu.h"
#include "order.h"
#include "order_table.h"
#include "product.h"
#include "product_table.h"
#include "search.h"

double ask_double(std::istream& in, std::ostream& out, const std::string& prompt) {
    out << prompt;
    std::string text;
    if (!std::getline(in, text)) {
        throw std::runtime_error("input end");
    }
    std::size_t used = 0;
    const double value = std::stod(text, &used);
    if (used != text.size()) {
        throw std::invalid_argument("expected a number");
    }
    return value;
}

int ask_int(std::istream& in, std::ostream& out, const std::string& prompt) {
    out << prompt;
    std::string text;
    if (!std::getline(in, text)) {
        throw std::runtime_error("input end");
    }
    std::size_t used = 0;
    const int value = std::stoi(text, &used);
    if (used != text.size()) {
        throw std::invalid_argument("expected an integer");
    }
    return value;
}

std::string ask_text(std::istream& in, std::ostream& out, const std::string& prompt) {
    out << prompt;
    std::string text;
    if (!std::getline(in, text)) {
        throw std::runtime_error("input end");
    }
    return text;
}

int main() {
    try {
        TechCategory tech_category;
        HomeCategory home_category;
        BooksCategory books_category;

        ProductTable products;
        CustomerTable customers;
        OrderTable orders;

        products.add(Product("laptop", "tech", 80000.0, 10));
        products.add(Product("bed", "home", 1200.0, 40));
        products.add(Product("something idk im tired", "books", 2500.0, 25));

        customers.add(Customer("Ivan", "ivan@gmail.com", 0.05));
        customers.add(Customer("Maria", "maria@ya.ru", 0.10));
        customers.add(Customer("Oleg", "oleg@ya.ru"));

        TypeFactory types;
        types.register_type("online", [](const OrderParams& p, std::istream& in, std::ostream& out) {
            const double delivery = ask_double(in, out, "delry price: ");
            return std::make_unique<OnlineOrder>(p.id, p.customer_id, *p.category, p.base_price,
                                                 delivery);
        });
        types.register_type("offline", [](const OrderParams& p, std::istream& in, std::ostream& out) {
            const std::string point = ask_text(in, out, "pickout points: ");
            const int days = ask_int(in, out, "how long it can be stored in days: ");
            return std::make_unique<OfflineOrder>(p.id, p.customer_id, *p.category, p.base_price,
                                                  point, days);
        });

        CriteriaFactory criteria;
        criteria.register_criteria("by_price", [](std::istream& in, std::ostream& out) {
            const double low = ask_double(in, out, "low limit: ");
            const double high = ask_double(in, out, "high limit: ");
            return std::make_unique<ByPrice>(low, high);
        });
        criteria.register_criteria("by_category", [](std::istream& in, std::ostream& out) {
            return std::make_unique<ByCategory>(ask_text(in, out, "category: "));
        });

        orders.add(std::make_unique<OnlineOrder>(1, 1, tech_category, 50000.0, 500.0));
        orders.add(std::make_unique<OfflineOrder>(2, 2, home_category, 12000.0, "1", 3));
        orders.add(std::make_unique<OnlineOrder>(3, 3, books_category, 1500.0, 300.0));
        orders.add(std::make_unique<OfflineOrder>(4, 1, tech_category, 30000.0, "2", 1));
        const std::vector<const ICategory*> categories{&tech_category, &home_category, &books_category};
        Menu menu(products, customers, orders, categories, types, criteria);
        menu.run(std::cin, std::cout);

    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
