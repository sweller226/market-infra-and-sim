#pragma once

#include <list>

#include "order.hpp"

struct PriceLevel {
    using OrderList = std::list<Order>;
    using iterator = OrderList::iterator;

    OrderList orderList;
};