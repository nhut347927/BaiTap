#include "order.h"
#include <iostream>

void check(kmin::Order copy, const kmin::Order& borrowed,
           const kmin::Order& original) {
    std::cout << std::boolalpha;
    std::cout << "copy is original: " << (&copy == &original) << '\n';
    std::cout << "borrowed is original: " << (&borrowed == &original) << '\n';
}

void addShotCopy(kmin::Order order) {
    kmin::addItem(order, 5000);       // shot cà phê thêm
}

void addShotShared(kmin::Order& order) {
    kmin::addItem(order, 5000);       // shot cà phê thêm
}

int main() {
    kmin::Order order{0, 0};
    kmin::addItem(order, 32000);      // bạc xỉu
    kmin::addItem(order, 25000, 2);   // hai bánh mì
    kmin::addItem(order, 29000, 0);   // bị từ chối
    std::cout << kmin::describe(order) << '\n';

    check(order, order, order);

    kmin::Order shots{0, 0};
    kmin::addItem(shots, 29000);      // cà phê sữa
    addShotCopy(shots);
    addShotShared(shots);
    addShotCopy(shots);
    std::cout << kmin::describe(shots) << '\n';
    return 0;
}
