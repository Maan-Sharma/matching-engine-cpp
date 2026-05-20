#pragma once

#include <map>
#include <vector>
#include <functional>

#include "PriceLevel.hpp"
#include "Trade.hpp"

class OrderBook
{

public:
    using BidBook = std::map<Price, PriceLevel, std::greater<Price>>;
    using AskBook = std::map<Price, PriceLevel>;

private:
    BidBook bids;
    AskBook asks;

    std::vector<Trade> trades;

public:
    BidBook &getBids()
    {
        return bids;
    }

    AskBook &getAsks()
    {
        return asks;
    }

    std::vector<Trade> &getTrades()
    {
        return trades;
    }
};
