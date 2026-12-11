#include "Lop.h"

#include <limits>

void SV::nhap() {
	cout << "Nhap ma sinh vien: ";
	getline(cin >> ws, masv);

	cout << "Nhap ho ten: ";
	getline(cin >> ws, hoten);

	while (true) {
		cout << "Nhap diem (0 - 10): ";
		if (cin >> diem && diem >= 0.0 && diem <= 10.0) {
			break;
		}
		cout << "Diem khong hop le. Vui long nhap lai!\n";
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
}

void SV::xuat() const {
	cout << "Ma SV: " << masv << " | Ho ten: " << hoten << " | Diem: " << diem << '\n';
}

string SV::getmasv() const {
	return masv;
}

void Lop::nhap() const {
	for (int i = 0; i < spt; ++i) {
		cout << "\n--- Nhap sinh vien thu " << i + 1 << " ---\n";
		sv[i].nhap();
	}
}

void Lop::xuat() const {
	if (spt <= 0 || sv == nullptr) {
		cout << "Danh sach lop rong!\n";
		return;
	}

	cout << "\n=== Danh sach sinh vien ===\n";
	for (int i = 0; i < spt; ++i) {
		cout << i + 1 << ". ";
		sv[i].xuat();
	}
}

void Lop::timkiemsv(string masv) const {
	bool timThay = false;
	for (int i = 0; i < spt; ++i) {
		if (sv[i].getmasv() == masv) {
			if (!timThay) {
				cout << "Tim thay sinh vien:\n";
				timThay = true;
			}
			sv[i].xuat();
		}
	}

	if (!timThay) {
		cout << "Khong tim thay sinh vien co ma \"" << masv << "\".\n";
	}
}

