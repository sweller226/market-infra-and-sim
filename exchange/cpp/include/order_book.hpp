#pragma once


#include <vector>
#include <map>
#include <unordered_map>

#include "order.hpp"
#include "price_level.hpp"
#include "order_location.hpp"

class OrderBook {
public:
    void add_order(Order order);
    void cancel_order(OrderId id);

private:
    std::map<Price, PriceLevel, std::greater<Price>> bids;
    std::map<Price, PriceLevel> asks;

    std::unordered_map<OrderId, OrderLocation> order_lookup;
};