#include "Diem.h"

#include <iostream>

int main()
{
    Diem A;
    std::cout << "Nhap diem A (x y): ";
    A.nhap();

    Diem B(3, 4);

    std::cout << "\nDiem A: " << A << '\n';
    std::cout << "Diem B: " << B << '\n';
    std::cout << "Khoang cach AB: " << A.khoangCach(B) << '\n';

    A.tinhTien(1, -2);
    std::cout << "Diem A sau khi tinh tien (1, -2): " << A << '\n';

    return 0;
}