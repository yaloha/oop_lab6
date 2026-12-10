#include "menu.h"

#include <cstddef>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <utility>

#include "commands.h"
#include "query.h"

Menu::Menu(ProductTable& products, CustomerTable& customers, OrderTable& orders, std::vector<const ICategory*> categories,
           const TypeFactory& kinds, const CriteriaFactory& criteria)
    : products_(products),
      customers_(customers),
      orders_(orders),
      categories_(std::move(categories)),
      types_(kinds),
      criteria_(criteria) {}

void Menu::print_menu(std::ostream& out) const {
    out << "\n============\n"
        << " 1. list products\n"
        << " 2. list customers\n"
        << " 3. list orders\n"
        << " 4. add product\n"
        << " 5. add customer\n"
        << " 6. add order\n"
        << " 7. find order by id\n"
        << " 8. select orders by criteria\n"
        << " 9. statistics by criteria (count, sum, average)\n"
        << "10. top-N by total\n"
        << "11. remove orders by criteria\n"
        << "12. remove order by id\n"
        << " 0. exit\n";
}

void Menu::run(std::istream& in, std::ostream& out) {
    while (true) {
        print_menu(out);
        std::string choice;
        if (!read_text(in, out, "> ", choice)) {
            out << "\nend of input\n";
            return;
        }
        if (choice == "0") {
            return;
        }
        try {
            if (choice == "1") {
                list_products(out);
            } else if (choice == "2") {
                list_customers(out);
            } else if (choice == "3") {
                list_orders(out);
            } else if (choice == "4") {
                add_product(in, out);
            } else if (choice == "5") {
                add_customer(in, out);
            } else if (choice == "6") {
                add_order(in, out);
            } else if (choice == "7") {
                find_order(in, out);
            } else if (choice == "8") {
                select_by_criteria(in, out);
            } else if (choice == "9") {
                statistics(in, out);
            } else if (choice == "10") {
                top_orders(in, out);
            } else if (choice == "11") {
                remove_by_criteria(in, out);
            } else if (choice == "12") {
                remove_order(in, out);
            } else {
                out << "no such item\n";
            }
        } catch (const std::exception& e) {
            out << "error: " << e.what() << '\n';
        }
        if (!wait_enter(in, out)) {
            return;
        }
    }
}

bool Menu::wait_enter(std::istream& in, std::ostream& out) const {
    out << "\npress Enter to return to the menu.";
    std::string line;
    if (!std::getline(in, line)) {
        out << '\n';
        return false;
    }
    return true;
}

void Menu::list_products(std::ostream& out) const {
    out << "id name category price stock\n";
    for (const auto& entry : products_.items()) {
        out << entry.second << '\n';
    }
    out << "total: " << products_.size() << '\n';
}

void Menu::list_customers(std::ostream& out) const {
    out << "id name email discount\n";
    for (const auto& entry : customers_.items()) {
        out << entry.second << '\n';
    }
    out << "total: " << customers_.size() << '\n';
}

void Menu::list_orders(std::ostream& out) const {
    out << "type id customer category base_price total\n";
    for (const auto& entry : orders_.items()) {
        out << *entry.second << '\n';
    }
    out << "total: " << orders_.size() << '\n';
}

void Menu::add_product(std::istream& in, std::ostream& out) {
    std::string name;
    std::string category;
    double price = 0.0;
    int stock = 0;
    if (!read_text(in, out, "product name: ", name)) return;
    if (!read_text(in, out, "category: ", category)) return;
    if (!read_double(in, out, "price: ", price)) return;
    if (!read_int(in, out, "in stock: ", stock)) return;

    const Product product(name, category, price, stock);
    if (!products_.add(product)) {
        out << "product with this id already exists\n";
        return;
    }
    out << "added: " << product << '\n';
}

void Menu::add_customer(std::istream& in, std::ostream& out) {
    std::string name;
    std::string email;
    double discount = 0.0;
    if (!read_text(in, out, "customer name: ", name)) return;
    if (!read_text(in, out, "email: ", email)) return;
    if (!read_double(in, out, "discount - [0-1]: ", discount)) return;

    const Customer customer(name, email, discount);
    if (!customers_.add(customer)) {
        out << "customer with this id exists\n";
        return;
    }
    out << "added: " << customer << '\n';
}

void Menu::add_order(std::istream& in, std::ostream& out) {
    const std::string type = ask_kind(in, out);
    if (type.empty()) return;

    uint64_t customer_id = 0;
    if (!read_uint(in, out, "customer id: ", customer_id)) return;
    if (!customers_.contains(customer_id)) {
        out << "no customer with this id\n";
        return;
    }

    const ICategory* category = ask_category(in, out);
    if (category == nullptr) {
        out << "invalid category\n";
        return;
    }

    OrderParams params;
    if (!read_double(in, out, "base price: ", params.base_price)) return;

    params.id = next_order_id();
    params.customer_id = customer_id;
    params.category = category;
    
    std::unique_ptr<Order> order = types_.create(type, params, in, out);
    if (!orders_.add(std::move(order))) {
        out << "order with this id already exists\n";
        return;
    }
    out << "order added: " << *orders_.find(params.id) << '\n';
}

void Menu::find_order(std::istream& in, std::ostream& out) {
    uint64_t id = 0;
    if (!read_uint(in, out, "order id: ", id)) return;

    const Order* order = orders_.find(id);
    if (order == nullptr) {
        out << "no order with id " << id << '\n';
        return;
    }
    out << *order << '\n';
}

void Menu::select_by_criteria(std::istream& in, std::ostream& out) {
    const std::unique_ptr<ISearch> criteria = ask_criteria(in, out);
    if (!criteria) return;

    const QueryService query(orders_);
    const std::vector<const Order*> found = query.select(*criteria);
    if (found.empty()) {
        out << "nothing found\n";
        return;
    }
    for (const Order* order : found) {
        out << *order << '\n';
    }
    out << "found: " << found.size() << '\n';
}

void Menu::statistics(std::istream& in, std::ostream& out) {
    const std::unique_ptr<ISearch> criteria = ask_criteria(in, out);
    if (!criteria) return;

    const QueryService query(orders_);
    const std::vector<const Order*> found = query.select(*criteria);
    const double sum = std::accumulate(found.begin(), found.end(), 0.0,
                                       [](const double acc, const Order* order) {
                                           return acc + order->total();
                                       });
    const double average = found.empty() ? 0.0 : sum / static_cast<double>(found.size());

    out << "count: " << query.count(*criteria) << '\n'
        << "sum: " << sum << '\n'
        << "average: " << average << '\n'
        << "sum over all orders: " << query.sum_totals() << '\n'
        << "average over all orders: " << query.average_total() << '\n';
}

void Menu::top_orders(std::istream& in, std::ostream& out) {
    uint64_t n = 0;
    if (!read_uint(in, out, "how many to show: ", n)) return;

    const QueryService query(orders_);
    const std::vector<const Order*> top = query.top_by_total(static_cast<std::size_t>(n));
    if (top.empty()) {
        out << "no orders\n";
        return;
    }
    for (const Order* order : top) {
        out << *order << '\n';
    }
}

void Menu::remove_by_criteria(std::istream& in, std::ostream& out) {
    const std::unique_ptr<ISearch> criteria = ask_criteria(in, out);
    if (!criteria) return;

    OrderCommands commands(orders_);
    const std::size_t removed = commands.remove_matching(*criteria);
    out << "removed: " << removed << ", left: " << orders_.size() << '\n';
}

void Menu::remove_order(std::istream& in, std::ostream& out) {
    uint64_t id = 0;
    if (!read_uint(in, out, "order id: ", id)) return;

    if (!orders_.remove(id)) {
        out << "no order with id " << id << '\n';
        return;
    }
    out << "order " << id << " removed\n";
}

bool Menu::read_text(std::istream& in, std::ostream& out, const std::string& prompt, std::string& value) const {
    out << prompt;
    return static_cast<bool>(std::getline(in, value));
}

bool Menu::read_uint(std::istream& in, std::ostream& out, const std::string& prompt, uint64_t& value) const {
    std::string text;
    if (!read_text(in, out, prompt, text)) return false;
    try {
        std::size_t used = 0;
        const unsigned long long parsed = std::stoull(text, &used);
        if (used != text.size()) {
            out << "expected an integer\n";
            return false;
        }
        value = static_cast<uint64_t>(parsed);
    } catch (const std::exception&) {
        out << "expected an integer\n";
        return false;
    }
    return true;
}

bool Menu::read_int(std::istream& in, std::ostream& out, const std::string& prompt, int& value) const {
    std::string text;
    if (!read_text(in, out, prompt, text)) return false;
    try {
        std::size_t used = 0;
        const int parsed = std::stoi(text, &used);
        if (used != text.size()) {
            out << "expected an integer\n";
            return false;
        }
        value = parsed;
    } catch (const std::exception&) {
        out << "expected an integer\n";
        return false;
    }
    return true;
}

bool Menu::read_double(std::istream& in, std::ostream& out, const std::string& prompt, double& value) const {
    std::string text;
    if (!read_text(in, out, prompt, text)) return false;
    try {
        std::size_t used = 0;
        const double parsed = std::stod(text, &used);
        if (used != text.size()) {
            out << "expected a number\n";
            return false;
        }
        value = parsed;
    } catch (const std::exception&) {
        out << "expected a number\n";
        return false;
    }
    return true;
}

const ICategory* Menu::ask_category(std::istream& in, std::ostream& out) const {
    out << "categories:\n";
    for (std::size_t i = 0; i < categories_.size(); ++i) {
        out << "  " << (i + 1) << ") " << categories_[i]->name() << '\n';
    }
    uint64_t index = 0;
    if (!read_uint(in, out, "category number: ", index)) return nullptr;
    if (index == 0 || index > categories_.size()) return nullptr;
    return categories_[index - 1];
}

std::string Menu::ask_kind(std::istream& in, std::ostream& out) const {
    const std::vector<std::string> names = types_.names();
    if (names.empty()) {
        out << "no order types registered\n";
        return {};
    }
    out << "order types:\n";
    for (std::size_t i = 0; i < names.size(); ++i) {
        out << "  " << (i + 1) << ") " << names[i] << '\n';
    }
    uint64_t index = 0;
    if (!read_uint(in, out, "type number: ", index)) return {};
    if (index == 0 || index > names.size()) {
        out << "no type with this number\n";
        return {};
    }
    return names[index - 1];
}

std::unique_ptr<ISearch> Menu::ask_criteria(std::istream& in, std::ostream& out) const {
    const std::vector<std::string> names = criteria_.names();
    if (names.empty()) {
        out << "no criteria registered\n";
        return nullptr;
    }
    out << "criteria:\n";
    for (std::size_t i = 0; i < names.size(); ++i) {
        out << "  " << (i + 1) << ") " << names[i] << '\n';
    }
    uint64_t index = 0;
    if (!read_uint(in, out, "criteria number: ", index)) return nullptr;
    if (index == 0 || index > names.size()) {
        out << "no criteria with this number\n";
        return nullptr;
    }

    return criteria_.create(names[index - 1], in, out);
}

uint64_t Menu::next_order_id() const {
    if (orders_.items().empty()) {
        return 1;
    }
    return orders_.items().rbegin()->first + 1;
}
