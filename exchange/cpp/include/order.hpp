#pragma once

#include <cstdint>

enum class Side {
    BUY = 0,
    SELL = 1,
};

using Price = uint64_t;
using OrderId = uint64_t;

struct Order {
    OrderId id;
    Side side;        // BUY / SELL
    Price price;
    uint64_t quantity;
    uint64_t timestamp;
};