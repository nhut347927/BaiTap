#ifndef KMIN_ORDER_H
#define KMIN_ORDER_H

namespace kmin {

struct Order {
    int itemCount;
    int total;      // đồng
};

bool addItem(Order& order, int price);
bool addItem(Order& order, int price, int quantity);
bool removeItem(Order& order, int price);

}  // namespace kmin

#endif
