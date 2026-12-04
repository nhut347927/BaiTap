#include "order.h"
#include <iostream>

int main() {
    kmin::Order order{0, 0};
    kmin::addItem(order, 32000);      // bạc xỉu
    kmin::addItem(order, 25000, 2);   // hai bánh mì
    kmin::addItem(order, 29000, 0);   // bị từ chối
    std::cout << "Items: " << order.itemCount << ", total: "
              << order.total << " đồng\n";
    return 0;
}
