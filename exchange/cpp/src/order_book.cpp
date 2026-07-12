// order_book.cpp

#include "../include/order_book.hpp"


void OrderBook::add_order(Order order)
{
    if (order.side == Side::BUY)
    {
        // Find or create price level
        auto& price_level = bids[order.price];

        // Add order to FIFO queue
        price_level.orderList.push_back(order);

        // Get iterator to newly inserted order
        auto iterator = price_level.orderList.end();
        --iterator;

        // Store lookup information
        order_lookup[order.id] = {
            Side::BUY,
            &price_level,
            iterator
        };
    }
    else
    {
        auto& price_level = asks[order.price];

        price_level.orderList.push_back(order);

        auto iterator = price_level.orderList.end();
        --iterator;

        order_lookup[order.id] = {
            Side::SELL,
            &price_level,
            iterator
        };
    }
}

void OrderBook::cancel_order(OrderId id)
{
    auto lookup = order_lookup.find(id);

    if (lookup == order_lookup.end())
    {
        return; // Order doesn't exist
    }

    OrderLocation& location = lookup->second;

    // Remove from the price level list
    PriceLevel* level = location.level;
    Price price = location.iterator->price;
    Side side = location.side;

    level->orderList.erase(location.iterator);

    // Remove lookup entry
    order_lookup.erase(lookup);

    // If the price level is now empty, remove it from the book too
    if (level->orderList.empty())
    {
        if (side == Side::BUY)
        {
            bids.erase(price);
        }
        else
        {
            asks.erase(price);
        }
    }
}