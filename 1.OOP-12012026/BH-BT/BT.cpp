#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

const int MAX_SV = 100;

struct SinhVien {
    string maSV;
    string hoTen;
    string gioiTinh;
    double diem;
};

// Chuyển chuỗi về chữ thường để so sánh không phân biệt hoa/thường
string toLowerStr(string s) {
    for (size_t i = 0; i < s.length(); ++i) {
        s[i] = static_cast<char>(tolower(static_cast<unsigned char>(s[i])));
    }
    return s;
}

// Kiểm tra giới tính nữ (hỗ trợ "Nu", "nu", "Nữ", "nữ")
bool laNu(const string& gioiTinh) {
    string s = toLowerStr(gioiTinh);
    return (s == "nu" || s == "nữ");
}

// Xếp loại học lực theo thang điểm 10
string xepLoai(double diem) {
    if (diem >= 8.0) return "Gioi";
    if (diem >= 6.5) return "Kha";
    if (diem >= 5.0) return "Trung binh";
    return "Yeu";
}

// Kiểm tra qua môn (điểm >= 5.0)
bool quaMon(const SinhVien& sv) {
    return sv.diem >= 5.0;
}

// In đường kẻ bảng
void inKeNgang(bool coXepLoai = false) {
    if (!coXepLoai) {
        cout << "+-----+------------+--------------------------+------------+--------+\n";
    } else {
        cout << "+-----+------------+--------------------------+------------+--------+------------+\n";
    }
}

// a. Nhập danh sách sinh viên
void nhapDanhSach(SinhVien ds[], int& n) {
    do {
        cout << "Nhap so luong sinh vien (1 - " << MAX_SV << "): ";
        if (!(cin >> n) || n < 1 || n > MAX_SV) {
            cout << "So luong khong hop le. Vui long nhap lai!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            n = 0;
        }
    } while (n < 1 || n > MAX_SV);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < n; ++i) {
        cout << "\n--- Nhap thong tin sinh vien thu " << i + 1 << " ---\n";
        cout << "Ma sinh vien: ";
        getline(cin, ds[i].maSV);

        cout << "Ho ten: ";
        getline(cin, ds[i].hoTen);

        cout << "Gioi tinh (Nam/Nu): ";
        getline(cin, ds[i].gioiTinh);

        do {
            cout << "Diem (0 - 10): ";
            if (!(cin >> ds[i].diem) || ds[i].diem < 0.0 || ds[i].diem > 10.0) {
                cout << "Diem khong hop le. Vui long nhap lai (0 - 10)!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                ds[i].diem = -1;
            }
        } while (ds[i].diem < 0.0 || ds[i].diem > 10.0);

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// b. Xuất danh sách sinh viên (định dạng đẹp)
void xuatDanhSach(const SinhVien ds[], int n) {
    if (n == 0) {
        cout << "Danh sach rong!\n";
        return;
    }

    cout << "\n==================== DANH SACH SINH VIEN ====================\n";
    inKeNgang(false);
    cout << "| " << left << setw(3) << "STT"
         << " | " << setw(10) << "Ma SV"
         << " | " << setw(24) << "Ho ten"
         << " | " << setw(10) << "Gioi tinh"
         << " | " << right << setw(6) << "Diem" << " |\n";
    inKeNgang(false);

    for (int i = 0; i < n; ++i) {
        cout << "| " << left << setw(3) << i + 1
             << " | " << setw(10) << ds[i].maSV
             << " | " << setw(24) << ds[i].hoTen
             << " | " << setw(10) << ds[i].gioiTinh
             << " | " << right << setw(6) << fixed << setprecision(2) << ds[i].diem << " |\n";
    }
    inKeNgang(false);
}

// c. In thông tin những sinh viên qua môn
void inSinhVienQuaMon(const SinhVien ds[], int n) {
    cout << "\n================ SINH VIEN QUA MON (Diem >= 5.0) ================\n";
    bool coSV = false;
    inKeNgang(false);
    cout << "| " << left << setw(3) << "STT"
         << " | " << setw(10) << "Ma SV"
         << " | " << setw(24) << "Ho ten"
         << " | " << setw(10) << "Gioi tinh"
         << " | " << right << setw(6) << "Diem" << " |\n";
    inKeNgang(false);

    int stt = 0;
    for (int i = 0; i < n; ++i) {
        if (quaMon(ds[i])) {
            coSV = true;
            ++stt;
            cout << "| " << left << setw(3) << stt
                 << " | " << setw(10) << ds[i].maSV
                 << " | " << setw(24) << ds[i].hoTen
                 << " | " << setw(10) << ds[i].gioiTinh
                 << " | " << right << setw(6) << fixed << setprecision(2) << ds[i].diem << " |\n";
        }
    }

    if (!coSV) {
        cout << "| Khong co sinh vien nao qua mon!                                   |\n";
    }
    inKeNgang(false);
}

// d. In bảng xếp loại sinh viên
void inBangXepLoai(const SinhVien ds[], int n) {
    if (n == 0) {
        cout << "Danh sach rong!\n";
        return;
    }

    cout << "\n========================= BANG XEP LOAI SINH VIEN =========================\n";
    inKeNgang(true);
    cout << "| " << left << setw(3) << "STT"
         << " | " << setw(10) << "Ma SV"
         << " | " << setw(24) << "Ho ten"
         << " | " << setw(10) << "Gioi tinh"
         << " | " << right << setw(6) << "Diem"
         << " | " << left << setw(10) << "Xep loai" << " |\n";
    inKeNgang(true);

    for (int i = 0; i < n; ++i) {
        cout << "| " << left << setw(3) << i + 1
             << " | " << setw(10) << ds[i].maSV
             << " | " << setw(24) << ds[i].hoTen
             << " | " << setw(10) << ds[i].gioiTinh
             << " | " << right << setw(6) << fixed << setprecision(2) << ds[i].diem
             << " | " << left << setw(10) << xepLoai(ds[i].diem) << " |\n";
    }
    inKeNgang(true);
}

// e. Cho biết tỉ lệ sinh viên qua môn (phần trăm)
double tiLeQuaMon(const SinhVien ds[], int n) {
    if (n == 0) return 0.0;
    int dem = 0;
    for (int i = 0; i < n; ++i) {
        if (quaMon(ds[i])) {
            ++dem;
        }
    }
    return (static_cast<double>(dem) / n) * 100.0;
}

// f. Tính điểm trung bình của các sinh viên
double tinhDiemTrungBinh(const SinhVien ds[], int n) {
    if (n == 0) return 0.0;
    double tong = 0.0;
    for (int i = 0; i < n; ++i) {
        tong += ds[i].diem;
    }
    return tong / n;
}

// g. Cho biết tên của sinh viên có điểm cao nhất
void inSinhVienDiemCaoNhat(const SinhVien ds[], int n) {
    if (n == 0) {
        cout << "Danh sach rong!\n";
        return;
    }

    double maxDiem = ds[0].diem;
    for (int i = 1; i < n; ++i) {
        if (ds[i].diem > maxDiem) {
            maxDiem = ds[i].diem;
        }
    }

    cout << "\nSinh vien co diem cao nhat (" << fixed << setprecision(2) << maxDiem << " diem):\n";
    for (int i = 0; i < n; ++i) {
        if (ds[i].diem == maxDiem) {
            cout << " - " << ds[i].hoTen << " (Ma SV: " << ds[i].maSV << ")\n";
        }
    }
}

// h. Cho biết có sinh viên nào là nữ và đạt loại giỏi không
void kiemTraNuGioi(const SinhVien ds[], int n) {
    bool timThay = false;
    for (int i = 0; i < n; ++i) {
        if (laNu(ds[i].gioiTinh) && xepLoai(ds[i].diem) == "Gioi") {
            if (!timThay) {
                cout << "\nCo sinh vien nu dat loai Gioi:\n";
                timThay = true;
            }
            cout << " - " << ds[i].hoTen << " (Ma SV: " << ds[i].maSV
                 << ", Diem: " << fixed << setprecision(2) << ds[i].diem << ")\n";
        }
    }

    if (!timThay) {
        cout << "\nKhong co sinh vien nao la nu va dat loai Gioi.\n";
    }
}

int main() {
    SinhVien ds[MAX_SV];
    int n = 0;
    int chon;

    do {
        cout << "\n================ MENU QUAN LY SINH VIEN ================\n";
        cout << "1. Nhap danh sach sinh vien (a)\n";
        cout << "2. Xuat danh sach sinh vien (b)\n";
        cout << "3. In thong tin sinh vien qua mon (c)\n";
        cout << "4. In bang xep loai sinh vien (d)\n";
        cout << "5. Ti le sinh vien qua mon (%) (e)\n";
        cout << "6. Diem trung binh cua cac sinh vien (f)\n";
        cout << "7. Ten sinh vien co diem cao nhat (g)\n";
        cout << "8. Kiem tra co sinh vien nu dat loai Gioi khong (h)\n";
        cout << "0. Thoat\n";
        cout << "========================================================\n";
        cout << "Chon chuc nang: ";

        if (!(cin >> chon)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            chon = -1;
        }

        if (chon >= 2 && chon <= 8 && n == 0) {
            cout << "Vui long nhap danh sach sinh vien truoc (chuc nang 1)!\n";
            continue;
        }

        switch (chon) {
            case 1:
                nhapDanhSach(ds, n);
                break;
            case 2:
                xuatDanhSach(ds, n);
                break;
            case 3:
                inSinhVienQuaMon(ds, n);
                break;
            case 4:
                inBangXepLoai(ds, n);
                break;
            case 5:
                cout << "\nTi le sinh vien qua mon: " << fixed << setprecision(2)
                     << tiLeQuaMon(ds, n) << "%\n";
                break;
            case 6:
                cout << "\nDiem trung binh cua cac sinh vien: " << fixed << setprecision(2)
                     << tinhDiemTrungBinh(ds, n) << "\n";
                break;
            case 7:
                inSinhVienDiemCaoNhat(ds, n);
                break;
            case 8:
                kiemTraNuGioi(ds, n);
                break;
            case 0:
                cout << "Da thoat chuong trinh.\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long chon lai!\n";
                break;
        }
    } while (chon != 0);

    return 0;
}