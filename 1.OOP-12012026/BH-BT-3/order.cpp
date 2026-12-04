#include "order.h"

namespace kmin {

bool addItem(Order& order, int price) {
    if (price <= 0) {
        return false;
    }
    order.itemCount = order.itemCount + 1;
    order.total = order.total + price;
    return true;
}

bool addItem(Order& order, int price, int quantity) {
    if (price <= 0 || quantity <= 0) {
        return false;
    }
    order.itemCount = order.itemCount + quantity;
    order.total = order.total + price * quantity;
    return true;
}

bool removeItem(Order& order, int price) {
    if (price <= 0 || order.itemCount == 0 || price > order.total) {
        return false;
    }
    order.itemCount = order.itemCount - 1;
    order.total = order.total - price;
    return true;
}

}  // namespace kmin
