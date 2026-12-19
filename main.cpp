#include <iostream>

struct Order
{
    int id;
    double price;
    int quantity;
    bool is_buy;
};

int main()
{
    Order order1 = {1, 123.4, 100, true};

    std::cout << "Order #" << order1.id << ": "
              << (order1.is_buy ? "BUY" : "SELL") << " "
              << order1.quantity << " shares @ " << order1.price << "\n";
    return 0;
}