#ifndef LOP_H
#define LOP_H

#include <iostream>
#include <string>

using namespace std;

class SV {
	private:
		string masv;
		string hoten;
		double diem;
	public:
		void xuat() const;
		void nhap();
		SV(string masv = "", string hoten = "", double diem = 0) :
			masv(masv), hoten(hoten), diem(diem) {}
		string getmasv() const;
};

class Lop {
	private:
		const int spt; // thanh vien du lieu hang
		SV *sv;
	public:
		Lop(int t) : spt(t > 0 ? t : 0) {
			sv = (spt > 0) ? new SV[spt] : nullptr;
		}
		~Lop() {
			delete[] sv;
		}
		Lop(const Lop&) = delete;
		Lop& operator=(const Lop&) = delete;

		void xuat() const; // ham thanh phan hang
		void nhap() const; // ham thanh phan hang
		void timkiemsv(string masv) const; // ham thanh phan hang
};

#endif