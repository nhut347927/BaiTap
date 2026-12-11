#include "Diem.h"

#include <cmath>

Diem::Diem() : x(0), y(0)
{
}

Diem::Diem(double hoanhDo, double tungDo) : x(hoanhDo), y(tungDo)
{
}

double Diem::layX() const
{
    return x;
}

double Diem::layY() const
{
    return y;
}

void Diem::datX(double hoanhDo)
{
    x = hoanhDo;
}

void Diem::datY(double tungDo)
{
    y = tungDo;
}

void Diem::nhap()
{
    std::cin >> x >> y;
}

void Diem::xuat() const
{
    std::cout << "(" << x << ", " << y << ")";
}

void Diem::tinhTien(double dx, double dy)
{
    x += dx;
    y += dy;
}

double Diem::khoangCach(const Diem& diemKhac) const
{
    double chenhLechX = x - diemKhac.x;
    double chenhLechY = y - diemKhac.y;
    return std::sqrt(chenhLechX * chenhLechX +
                     chenhLechY * chenhLechY);
}

std::ostream& operator<<(std::ostream& out, const Diem& diem)
{
    out << "(" << diem.layX() << ", " << diem.layY() << ")";
    return out;
}