#include <gtest/gtest.h>

#include <cstdint>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "commands.h"
#include "customer.h"
#include "customer_table.h"
#include "factory.h"
#include "order.h"
#include "order_table.h"
#include "product.h"
#include "product_table.h"
#include "query.h"
#include "search.h"

namespace {

TechCategory tech;
HomeCategory home;
BooksCategory books;

std::unique_ptr<Order> make_online(const uint64_t id, const ICategory& category, const double base_price, const double delivery) {
    return std::make_unique<OnlineOrder>(id, 1, category, base_price, delivery);
}

std::unique_ptr<Order> make_offline(const uint64_t id, const ICategory& category, const double base_price) {
    return std::make_unique<OfflineOrder>(id, 1, category, base_price, "1", 2);
}

} 

TEST(ProductTest, RejectsInvalid) {
    EXPECT_THROW(Product("bed", "home", -1.0, 5), std::invalid_argument);
    EXPECT_THROW(Product("bed", "home", 10.0, -5), std::invalid_argument);
    EXPECT_THROW(Product("", "home", 10.0, 5), std::invalid_argument);
}

TEST(ProductTest, EqualityById) {
    const Product first("bed", "home", 10.0, 5);
    const Product second("bed", "home", 10.0, 5);
    EXPECT_FALSE(first == second);
}

TEST(CustomerTest, ValidatesEmail) {
    EXPECT_TRUE(Customer::validate_email("ivan@example.com"));
    EXPECT_FALSE(Customer::validate_email("ivan.example.com"));
    EXPECT_FALSE(Customer::validate_email("@example.com"));
    EXPECT_FALSE(Customer::validate_email("ivan@"));
    EXPECT_FALSE(Customer::validate_email("a@b@c"));
}

TEST(OrderTest, OnlineIncludesCommAndDel) {
    const OnlineOrder order(1, 1, tech, 1000.0, 100.0);
    EXPECT_DOUBLE_EQ(order.total(), 1936.0);
}

TEST(OrderTest, OfflineTotalCat) {
    const OfflineOrder order(1, 1, home, 1000.0, "1", 3);
    EXPECT_DOUBLE_EQ(order.total(), 2500.0);
}

TEST(OrderTest, RejectsNegativePrice) {
    EXPECT_THROW(OnlineOrder(1, 1, tech, -1.0, 0.0), std::invalid_argument);
}

TEST(ProductTableTest, RejectsDuplId) {
    ProductTable table;
    const Product product("bed", "home", 10.0, 5);
    EXPECT_TRUE(table.add(product));
    EXPECT_FALSE(table.add(product));
    EXPECT_EQ(table.size(), 1u);
}

TEST(ProductTableTest, UpdateAndRemove) {
    ProductTable table;
    const Product product("bed", "home", 10.0, 5);
    ASSERT_TRUE(table.add(product));

    EXPECT_FALSE(table.update(Product("lamp", "home", 30.0, 1)));

    EXPECT_TRUE(table.remove(product.id()));
    EXPECT_FALSE(table.contains(product.id()));
    EXPECT_EQ(table.find(product.id()), nullptr);
    EXPECT_EQ(table.size(), 0u);
}

TEST(CustomerTableTest, AddContainsRemove) {
    CustomerTable table;
    const Customer customer("ivan", "ivan@gmail.com", 0.1);
    ASSERT_TRUE(table.add(customer));
    ASSERT_TRUE(table.contains(customer.id()));

    const Customer* found = table.find(customer.id());
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->email(), "ivan@gmail.com");

    EXPECT_TRUE(table.remove(customer.id()));
    EXPECT_EQ(table.size(), 0u);
}

TEST(OrderTableTest, AddFindRemove) {
    OrderTable table;
    EXPECT_FALSE(table.add(nullptr));

    ASSERT_TRUE(table.add(make_online(1, tech, 100.0, 10.0)));
    ASSERT_TRUE(table.add(make_offline(2, home, 200.0)));

    EXPECT_EQ(table.size(), 2u);
    ASSERT_NE(table.find(1), nullptr);
    EXPECT_EQ(table.find(1)->type(), "online");

    EXPECT_TRUE(table.remove(1));
    EXPECT_FALSE(table.remove(1));
    EXPECT_EQ(table.find(1), nullptr);
}

TEST(ByPriceTest, MatchesRangeAndRejectsInvertedRange) {
    const OfflineOrder order(1, 1, tech, 100.0, "1", 1);
    EXPECT_TRUE(ByPrice(180.0, 180.0).matches(order));
    EXPECT_TRUE(ByPrice(0.0, 200.0).matches(order));
    EXPECT_FALSE(ByPrice(200.0, 300.0).matches(order));

    EXPECT_THROW(ByPrice(200.0, 100.0), std::invalid_argument);
}

TEST(ByCategoryTest, MatchesCategoryName) {
    const OfflineOrder order(1, 1, books, 100.0, "1", 1);
    EXPECT_TRUE(ByCategory("books").matches(order));
    EXPECT_FALSE(ByCategory("tech").matches(order));
    EXPECT_THROW(ByCategory(""), std::invalid_argument);
}

TEST(QueryServiceTest, SelectAndCount) {
    OrderTable table;
    ASSERT_TRUE(table.add(make_offline(1, tech, 100.0)));
    ASSERT_TRUE(table.add(make_offline(2, home, 100.0)));
    ASSERT_TRUE(table.add(make_offline(3, books, 100.0)));

    const QueryService query(table);
    const ByPrice cheap(0.0, 200.0);
    EXPECT_EQ(query.count(cheap), 2u);

    const std::vector<const Order*> found = query.select(cheap);
    ASSERT_EQ(found.size(), 2u);
    EXPECT_EQ(found[0]->id(), 1u);
    EXPECT_EQ(found[1]->id(), 3u);
}

TEST(QueryServiceTest, TopN) {
    OrderTable table;
    ASSERT_TRUE(table.add(make_offline(1, books, 100.0)));
    ASSERT_TRUE(table.add(make_offline(2, home, 100.0)));
    ASSERT_TRUE(table.add(make_offline(3, tech, 100.0)));

    const QueryService query(table);
    EXPECT_DOUBLE_EQ(query.sum_totals(), 450.0);
    EXPECT_DOUBLE_EQ(query.average_total(), 150.0);

    const std::vector<const Order*> top = query.top_by_total(2);
    ASSERT_EQ(top.size(), 2u);
    EXPECT_EQ(top[0]->id(), 2u);
    EXPECT_EQ(top[1]->id(), 3u);
    EXPECT_EQ(query.top_by_total(10).size(), 3u);
}

TEST(OrderCommandsTest, RemoveMatching) {
    OrderTable table;
    ASSERT_TRUE(table.add(make_offline(1, tech, 100.0)));
    ASSERT_TRUE(table.add(make_offline(2, home, 100.0)));
    ASSERT_TRUE(table.add(make_offline(3, tech, 100.0)));

    OrderCommands commands(table);
    EXPECT_EQ(commands.remove_matching(ByCategory("tech")), 2u);
    EXPECT_EQ(table.size(), 1u);
    EXPECT_EQ(commands.remove_matching(ByCategory("tech")), 0u);
}

TEST(TypeFactoryTest, CreatesRegisteredTypeRejectsUnknown) {
    TypeFactory types;
    types.register_type("online", [](const OrderParams& p, std::istream& in, std::ostream&) {
        double delivery = 0.0;
        in >> delivery;
        return std::make_unique<OnlineOrder>(p.id, p.customer_id, *p.category, p.base_price, delivery);
    });

    ASSERT_TRUE(types.contains("online"));
    EXPECT_EQ(types.names().size(), 1u);

    OrderParams params;
    params.id = 7;
    params.customer_id = 2;
    params.category = &tech;
    params.base_price = 100.0;

    std::istringstream input("10.0");
    std::ostringstream output;

    const std::unique_ptr<Order> order = types.create("online", params, input, output);
    ASSERT_NE(order, nullptr);
    EXPECT_EQ(order->id(), 7u);
    EXPECT_EQ(order->type(), "online");

    EXPECT_THROW(types.create("unknown", params, input, output), std::out_of_range);

    params.category = nullptr;
    EXPECT_THROW(types.create("online", params, input, output), std::invalid_argument);
}

TEST(CriteriaFactoryTest, CreatesRegisteredCritRejectsUnknown) {
    CriteriaFactory criteria;
    criteria.register_criteria("by_price", [](std::istream& in, std::ostream&) {
        double low = 0.0;
        double high = 0.0;
        in >> low >> high;
        return std::make_unique<ByPrice>(low, high);
    });

    EXPECT_EQ(criteria.names().size(), 1u);

    std::istringstream input("0 100");
    std::ostringstream output;
    const std::unique_ptr<ISearch> by_price = criteria.create("by_price", input, output);
    ASSERT_NE(by_price, nullptr);

    const OfflineOrder order(1, 1, books, 100.0, "1", 1);  // 20
    EXPECT_TRUE(by_price->matches(order));

    EXPECT_THROW(criteria.create("unknown", input, output), std::out_of_range);
}
