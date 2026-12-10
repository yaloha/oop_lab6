#pragma once
#include <cstddef>

#include "order_table.h"
#include "search.h"

class OrderCommands {
public:
    explicit OrderCommands(OrderTable& table);

    std::size_t remove_matching(const ISearch& criteria);

private:
    OrderTable& table_;
};
