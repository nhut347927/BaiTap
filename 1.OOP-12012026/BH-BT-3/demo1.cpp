#include <iostream>

struct Order {
    int itemCount;
    int total;      // đồng
};

bool addItem(Order& order, int price) {
    if (price <= 0) {
        return false;   // từ chối giá vô lý
    }
    order.itemCount = order.itemCount + 1;
    order.total = order.total + price;
    return true;
}

bool removeItem(Order& order, int price) {
    if (price <= 0 || order.itemCount == 0 || price > order.total) {
        return false;   // từ chối yêu cầu vô lý
    }
    order.itemCount = order.itemCount - 1;
    order.total = order.total - price;
    return true;
}

int main() {
    Order order{0, 0};
    addItem(order, 32000);   // bạc xỉu
    addItem(order, 35000);   // trà đào
    std::cout << "Items: " << order.itemCount << ", total: "
              << order.total << " đồng\n";
    return 0;
}
