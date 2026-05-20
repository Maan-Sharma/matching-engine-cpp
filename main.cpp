#include <random>

#include "Utils.hpp"
#include "MatchingEngine.hpp"

int main()
{
    MatchingEngine engine;

    constexpr int TOTAL_ORDERS = 100000;

    std::mt19937 rng(42);

    std::uniform_int_distribution<int>
        priceDist(240, 260);

    std::uniform_int_distribution<int>
        qtyDist(1, 100);

    std::uniform_int_distribution<int>
        sideDist(0, 1);

    for (int i = 1;
         i <= TOTAL_ORDERS;
         ++i)
    {
        Order order;

        order.oredrId = i;

        order.side =
            sideDist(rng) == 0
                ? Side::Buy
                : Side::Sell;

        order.orderType =
            OrderType::Limit;

        order.price =
            priceDist(rng);

        order.quantity =
            qtyDist(rng);

        order.timestamp =
            getTimeStamp();

        engine.addOrder(order);
    }

    engine.printBook();

    engine.printTrades();

    return 0;
}