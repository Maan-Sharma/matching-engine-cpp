#pragma once
#include "Types.hpp"

struct Trade
{
    OrderId buyOrderId;
    OrderId SellOrderId;
    Price executionPrice;
    Quantity qantity;
    Timestamp timestamp;
};
