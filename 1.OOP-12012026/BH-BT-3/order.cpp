#include "order.h"

#include <cstdio>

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

bool addAll(Order& order, const std::vector<int>& prices) {
    for (int price : prices) {
        if (price <= 0) {
            return false;   // từ chối cả lô
        }
    }
    for (int price : prices) {
        addItem(order, price);
    }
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

std::string describe(const Order& order) {
    return "Items: " + std::to_string(order.itemCount) + ", total: "
           + std::to_string(order.total) + " đồng";
}

bool writeReceipt(const Order& order, const char* path) {
    std::FILE* file = std::fopen(path, "w");
    if (file == nullptr) {
        return false;   // không mở được
    }
    std::fputs("Kmin Café\n", file);
    std::fputs((describe(order) + "\n").c_str(), file);
    if (order.total >= 50000) {
        std::fputs("Loyalty stamp: 1\n", file);
    }
    std::fclose(file);  // luôn chạy
    return true;
}

bool writeNote(const char* path, const std::string& text) {
    if (text.empty()) {
        return false;
    }
    std::FILE* file = std::fopen(path, "w");
    if (file == nullptr) {
        return false;
    }
    std::fputs((text + "\n").c_str(), file);
    std::fclose(file);
    return true;
}

}  // namespace kmin
