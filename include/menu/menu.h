#pragma once
#include <cstdint>
#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "category.h"
#include "customer_table.h"
#include "factory.h"
#include "order_table.h"
#include "product_table.h"
#include "search.h"

class Menu {
private:
    ProductTable& products_;
    CustomerTable& customers_;
    OrderTable& orders_;
    std::vector<const ICategory*> categories_;
    const TypeFactory& types_;
    const CriteriaFactory& criteria_;

    void print_menu(std::ostream& out) const;

    void list_products(std::ostream& out) const;
    void list_customers(std::ostream& out) const;
    void list_orders(std::ostream& out) const;

    void add_product(std::istream& in, std::ostream& out);
    void add_customer(std::istream& in, std::ostream& out);
    void add_order(std::istream& in, std::ostream& out);

    void find_order(std::istream& in, std::ostream& out);
    void select_by_criteria(std::istream& in, std::ostream& out);
    void statistics(std::istream& in, std::ostream& out);
    void top_orders(std::istream& in, std::ostream& out);
    void remove_by_criteria(std::istream& in, std::ostream& out);
    void remove_order(std::istream& in, std::ostream& out);

    bool read_text(std::istream& in, std::ostream& out, const std::string& prompt, std::string& value) const;
    bool wait_enter(std::istream& in, std::ostream& out) const;
    bool read_uint(std::istream& in, std::ostream& out, const std::string& prompt, uint64_t& value) const;
    bool read_int(std::istream& in, std::ostream& out, const std::string& prompt, int& value) const;
    bool read_double(std::istream& in, std::ostream& out, const std::string& prompt, double& value) const;

    const ICategory* ask_category(std::istream& in, std::ostream& out) const;
    std::string ask_type(std::istream& in, std::ostream& out) const;
    std::unique_ptr<ISearch> ask_criteria(std::istream& in, std::ostream& out) const;
    uint64_t next_order_id() const;

public:
    Menu(ProductTable& products, CustomerTable& customers, OrderTable& orders,
         std::vector<const ICategory*> categories,
         const TypeFactory& types, const CriteriaFactory& criteria);

    void run(std::istream& in, std::ostream& out);

};
