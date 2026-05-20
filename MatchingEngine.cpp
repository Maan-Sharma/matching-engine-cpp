
#include "Utils.hpp"
#include "MatchingEngine.hpp"

MatchingEngine::MatchingEngine()
    : logger("trades.log")
{
}
void MatchingEngine::addOrder(Order order)
{
    if (order.side == Side::Buy)
    {
        processBuy(order);
    }
    else
    {
        processSell(order);
    }
}

void MatchingEngine::processBuy(Order order)
{
    auto &asks =
        orderBook.getAsks();

    auto &trades =
        orderBook.getTrades();

    while (order.quantity > 0 &&
           !asks.empty())
    {
        auto bestAskIt =
            asks.begin();

        Price bestAskPrice =
            bestAskIt->first;

        bool canMatch =
            order.orderType == OrderType::Market ||

            order.price >= bestAskPrice;

        if (!canMatch)
        {
            break;
        }

        auto &level =
            bestAskIt->second;

        Order &restingSell =
            level.orders.front();

        Quantity tradedQuantity =
            std::min(
                order.quantity,
                restingSell.quantity);

        Trade trade{
            order.oredrId,
            restingSell.oredrId,
            bestAskPrice,
            tradedQuantity,
            getTimeStamp()

        };

        trades.push_back(trade);

        std::stringstream ss;

        ss
            << "TRADE | BUY="
            << trade.buyOrderId

            << " SELL="
            << trade.SellOrderId

            << " PRICE="
            << trade.executionPrice

            << " QTY="
            << trade.qantity;

        logger.log(ss.str());

        order.quantity -= tradedQuantity;

        restingSell.quantity -= tradedQuantity;

        level.totalQuantity -= tradedQuantity;

        if (restingSell.quantity == 0)
        {
            level.orders.pop_front();
        }

        if (level.orders.empty())
        {
            asks.erase(bestAskIt);
        }
    }

    if (order.quantity > 0 &&
        order.orderType == OrderType::Limit)
    {
        auto &bids =
            orderBook.getBids();

        auto &level =
            bids[order.price];

        level.price =
            order.price;

        level.orders.push_back(order);

        level.totalQuantity +=
            order.quantity;
    }
}
void MatchingEngine::processSell(Order order)
{
    auto &bids =
        orderBook.getBids();

    auto &trades =
        orderBook.getTrades();

    while (order.quantity > 0 &&
           !bids.empty())
    {
        auto bestBidIt =
            bids.begin();

        Price bestBidPrice =
            bestBidIt->first;

        bool canMatch =
            order.orderType == OrderType::Market ||

            order.price <= bestBidPrice;

        if (!canMatch)
        {
            break;
        }

        auto &level =
            bestBidIt->second;

        Order &restingBuy =
            level.orders.front();

        Quantity tradedQuantity =
            std::min(
                order.quantity,
                restingBuy.quantity);

        Trade trade{
            restingBuy.oredrId,
            order.oredrId,
            bestBidPrice,
            tradedQuantity,
            getTimeStamp()

        };

        trades.push_back(trade);

        std::stringstream ss;

        ss
            << "TRADE | BUY="
            << trade.buyOrderId

            << " SELL="
            << trade.SellOrderId

            << " PRICE="
            << trade.executionPrice

            << " QTY="
            << trade.qantity;

        logger.log(ss.str());

        order.quantity -= tradedQuantity;

        restingBuy.quantity -= tradedQuantity;

        level.totalQuantity -= tradedQuantity;

        if (restingBuy.quantity == 0)
        {
            level.orders.pop_front();
        }

        if (level.orders.empty())
        {
            bids.erase(bestBidIt);
        }
    }

    if (order.quantity > 0 &&
        order.orderType == OrderType::Limit)
    {
        auto &asks =
            orderBook.getAsks();

        auto &level =
            asks[order.price];

        level.price =
            order.price;

        level.orders.push_back(order);

        level.totalQuantity +=
            order.quantity;
    }
}
void MatchingEngine::printBook()
{
    std::cout
        << "\n==================================================\n";

    std::cout
        << "                 LIVE ORDER BOOK\n";

    std::cout
        << "==================================================\n";

    // ==================================================
    // ASKS
    // ==================================================

    std::cout
        << "\n================ SELL ORDERS =====================\n";

    std::cout
        << "PRICE\t\tQUANTITY\n";

    for (const auto &pair : orderBook.getAsks())
    {
        const Price &price =
            pair.first;

        const PriceLevel &level =
            pair.second;

        std::cout
            << price
            << "\t\t"
            << level.totalQuantity
            << '\n';
    }

    // ==================================================
    // BIDS
    // ==================================================

    std::cout
        << "\n================ BUY ORDERS ======================\n";

    std::cout
        << "PRICE\t\tQUANTITY\n";

    for (const auto &pair : orderBook.getBids())
    {
        const Price &price =
            pair.first;

        const PriceLevel &level =
            pair.second;

        std::cout
            << price
            << "\t\t"
            << level.totalQuantity
            << '\n';
    }

    // ==================================================
    // BEST BID / ASK
    // ==================================================

    std::cout
        << "\n==================================================\n";

    if (!orderBook.getBids().empty())
    {
        std::cout
            << "BEST BID : "
            << orderBook.getBids().begin()->first
            << '\n';
    }

    if (!orderBook.getAsks().empty())
    {
        std::cout
            << "BEST ASK : "
            << orderBook.getAsks().begin()->first
            << '\n';
    }

    if (!orderBook.getBids().empty() &&
        !orderBook.getAsks().empty())
    {
        Price spread =
            orderBook.getAsks().begin()->first -
            orderBook.getBids().begin()->first;

        std::cout
            << "SPREAD   : "
            << spread
            << '\n';
    }

    std::cout
        << "==================================================\n";
}

void MatchingEngine::printTrades()
{
    std::cout
        << "\n==================================================\n";

    std::cout
        << "                 TRADE HISTORY\n";

    std::cout
        << "==================================================\n";

    for (const auto &trade : orderBook.getTrades())
    {
        std::cout
            << "BUY_ORDER="
            << trade.buyOrderId

            << " | SELL_ORDER="
            << trade.SellOrderId

            << " | PRICE="
            << trade.executionPrice

            << " | QTY="
            << trade.qantity

            << '\n';
    }

    std::cout
        << "==================================================\n";
}