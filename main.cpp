#include <iostream>
#include <map>

struct Order
{
    int id;
    double price;
    int quantity;
    bool is_buy;

    Order(int i, double p, int q, bool buy) : id(i), price(p), quantity(q), is_buy(buy) {

                                              }
};

class OrderBook
{

private:
    std::map<double, int, std::greater<double>> bids;
    std::map<double, int> asks;

public:
    void addorder(const Order &order)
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

    void removeorder(double price, int quantity, bool is_buy)
    {
        if (is_buy)
        {
            bids[price] -= quantity;
            if (bids[price] <= 0)
            {
                bids.erase(price);
            }
        }
        else
        {
            asks[price] -= quantity;
            if (asks[price] <= 0)
            {
                asks.erase(price);
            }
        }
    }
};

int main()
{
    OrderBook book;

    Order order1(1, 123.4, 100, true);
    Order order2(2, 125.0, 50, false);
    book.addorder(order1);
    book.addorder(order2);
    book.removeorder(123.4, 40, true);
    std::cout << "Orders added and updated successfully.\n";

    return 0;
}