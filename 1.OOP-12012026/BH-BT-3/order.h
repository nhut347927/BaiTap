#ifndef KMIN_ORDER_H
#define KMIN_ORDER_H

#include <string>

namespace kmin {

struct Order {
    int itemCount;
    int total;      // đồng
};

bool addItem(Order& order, int price);
bool addItem(Order& order, int price, int quantity);
bool removeItem(Order& order, int price);
std::string describe(const Order& order);

}  // namespace kmin

#endif
