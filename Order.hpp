#pragma once

#include "Types.hpp"
#include <cstdint>

enum class Side : uint8_t
{
    Buy,
    Sell
};

enum class OrderType : uint8_t
{
    Limit,
    Market
};

struct Order
{
    OrderId oredrId;
    Side side;
    OrderType orderType;
    Price price;
    Quantity quantity;
    Timestamp timestamp;
};
