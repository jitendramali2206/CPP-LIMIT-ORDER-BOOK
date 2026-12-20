#include <iostream>
#include <map>
#include <iomanip>
#include <vector>

struct Order
{
    int id;
    double price;
    int quantity;
    bool is_buy;

    Order(int i, double p, int q, bool buy) : id(i), price(p), quantity(q), is_buy(buy)
    {
    }
};

class OrderBook
{

private:
    std::map<double, int, std::greater<double>> bids;
    std::map<double, int> asks;

public:
    void addOrder(const Order &order)
    {
        if (order.is_buy)
        {
            bids[order.price] += order.quantity;
        }
        else
        {
            asks[order.price] += order.quantity;
        }
    }

    void removeOrder(double price, int quantity, bool is_buy)
    {
        if (is_buy)
        {
            auto it = bids.find(price);
            if (it != bids.end())
            {
                it->second -= quantity;
                if (it->second <= 0)
                {
                    bids.erase(it);
                }
            }
        }
        else
        {
            auto it = asks.find(price);
            if (it != asks.end())
            {
                it->second -= quantity;
                if (it->second <= 0)
                {
                    asks.erase(it);
                }
            }
        }
    }

    double getBestBid() const
    {
        if (bids.empty())
            return 0.0;
        return bids.begin()->first;
    }

    double getBestAsk() const
    {
        if (asks.empty())
            return 0.0;
        return asks.begin()->first;
    }

    double getSpread() const
    {
        double bid = getBestBid();
        double ask = getBestAsk();
        if (bid == 0 || ask == 0)
            return 0.0;
        return ask - bid;
    }

    double getMidPrice() const
    {
        double bid = getBestBid();
        double ask = getBestAsk();
        if (bid == 0 || ask == 0)
            return 0.0;
        return (ask + bid) / 2;
    }

    void printTopOfBook() const
    {
        std::cout << "\n==Order Book (Top levels) ==\n";
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Bids(Buy Orders) : \n";
        int count = 0;
        for (const auto &[price, quantity] : bids)
        {
            if (count++ >= 5)
            {
                break;
            }
            std::cout << " " << price << " @ " << quantity << "\n";
        }
        count = 0;
        std::cout << "Asks(Sell Orders) : \n";
        for (const auto &[price, quantity] : asks)
        {
            if (count++ >= 5)
            {
                break;
            }
            std::cout << " " << price << " @ " << quantity << "\n";
        }
        std::cout << "\nBest Bid : " << getBestBid() << "\n";
        std::cout << "Best Ask : " << getBestAsk() << "\n";
        std::cout << "Spread : " << getSpread() << "\n";
        std::cout << "Mid Price : " << getMidPrice() << "\n";
    }
};

int main()
{
    OrderBook book;

    std::vector<Order> orders = {

        {1, 123.40, 100, true},
        {2, 123.40, 50, true},
        {3, 123.20, 200, true},
        {4, 122.90, 75, true},
        {5, 125.00, 50, false},
        {6, 125.50, 120, false},
        {7, 126.10, 80, false}};
    for (const auto &order : orders)
    {
        book.addOrder(order);
    }
    book.printTopOfBook();

    book.removeOrder(123.40, 40, true);
    book.removeOrder(125.00, 50, false);

    std::cout << "\n--- After Removals ---\n";
    book.printTopOfBook();
    return 0;
}