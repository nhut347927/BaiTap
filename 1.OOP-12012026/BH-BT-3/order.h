#ifndef KMIN_ORDER_H
#define KMIN_ORDER_H

#include <string>
#include <vector>

namespace kmin {

struct Order {
    int itemCount;
    int total;      // đồng
};

bool addItem(Order& order, int price);
bool addItem(Order& order, int price, int quantity);
bool addAll(Order& order, const std::vector<int>& prices);
bool removeItem(Order& order, int price);
std::string describe(const Order& order);
bool writeReceipt(const Order& order, const char* path);
bool writeNote(const char* path, const std::string& text);

}  // namespace kmin

#endif
