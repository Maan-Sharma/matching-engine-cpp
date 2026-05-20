#pragma once

#include <deque>
#include "Order.hpp"

struct PriceLevel
{
    Price price;
    std::deque<Order> orders;
    Quantity totalQuantity = 0;
};
