#ifndef DIEM_H
#define DIEM_H

#include <iostream>

class Diem
{
private:
    double x;
    double y;

public:
    Diem();
    Diem(double hoanhDo, double tungDo);

    double layX() const;
    double layY() const;
    void datX(double hoanhDo);
    void datY(double tungDo);

    void nhap();
    void xuat() const;
    void tinhTien(double dx, double dy);
    double khoangCach(const Diem& diemKhac) const;
};

std::ostream& operator<<(std::ostream& out, const Diem& diem);

#endif