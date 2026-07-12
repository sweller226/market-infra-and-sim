#pragma once

#include "order.hpp"
#include "price_level.hpp"

struct OrderLocation {
    Side side;
    PriceLevel* level;
    PriceLevel::iterator iterator;
};