#pragma once

#include <sstream>
#include <iostream>
#include <algorithm>

#include "OrderBook.hpp"
#include "Logger.hpp"
#include "Utils.hpp"

class MatchingEngine
{
private:
    OrderBook orderBook;

    Logger logger;

public:
    MatchingEngine();

    void addOrder(Order order);
    void processBuy(Order order);
    void processSell(Order order);
    void printBook();
    void printTrades();
};
