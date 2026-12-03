#include <iostream>
#include <limits>
#include <string>

using namespace std;

// Kiểm tra số nguyên tố
bool laSoNguyenTo(long long x) {
    if (x < 2) return false;
    for (long long i = 2; i * i <= x; ++i) {
        if (x % i == 0) return false;
    }
    return true;
}

// Hỗ trợ nhập một số nguyên hợp lệ trong đoạn [minVal, maxVal]
int nhapSoNguyen(const string& prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            return val;
        }
        cout << "Gia tri khong hop le. Vui long nhap lai!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Hỗ trợ nhập một số thực hợp lệ
double nhapSoThuc(const string& prompt) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            return val;
        }
        cout << "Gia tri khong hop le. Vui long nhap lai!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// 1. Nhập mảng động các số thực
void nhapMang(double*& a, int& n) {
    if (a != nullptr) {
        delete[] a;
        a = nullptr;
        n = 0;
    }

    n = nhapSoNguyen("Nhap so luong phan tu n (n > 0): ", 1, numeric_limits<int>::max());
    a = new double[n];

    for (int i = 0; i < n; ++i) {
        cout << "a[" << i << "] = ";
        while (!(cin >> a[i])) {
            cout << "Gia tri khong hop le. Nhap lai a[" << i << "] = ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// 2. Xuất mảng
void xuatMang(const double* a, int n) {
    if (a == nullptr || n <= 0) {
        cout << "Mang rong!\n";
        return;
    }

    cout << "Cac phan tu trong mang: ";
    for (int i = 0; i < n; ++i) {
        cout << a[i];
        if (i < n - 1) cout << "  ";
    }
    cout << "\n";
}

// 3. In các phần tử âm
void inPhanTuAm(const double* a, int n) {
    if (a == nullptr || n <= 0) {
        cout << "Mang rong!\n";
        return;
    }

    bool coPhanTuAm = false;
    cout << "Cac phan tu am trong mang: ";
    for (int i = 0; i < n; ++i) {
        if (a[i] < 0) {
            cout << a[i] << "  ";
            coPhanTuAm = true;
        }
    }

    if (!coPhanTuAm) {
        cout << "(Khong co phan tu am nao)";
    }
    cout << "\n";
}

// 4. In các số có phần nguyên là số nguyên tố
void inPhanNguyenNguyenTo(const double* a, int n) {
    if (a == nullptr || n <= 0) {
        cout << "Mang rong!\n";
        return;
    }

    bool timThay = false;
    cout << "Cac so co phan nguyen la so nguyen to: ";
    for (int i = 0; i < n; ++i) {
        if (a[i] >= 2.0) {
            long long phanNguyen = static_cast<long long>(a[i]);
            if (laSoNguyenTo(phanNguyen)) {
                cout << a[i] << "  ";
                timThay = true;
            }
        }
    }

    if (!timThay) {
        cout << "(Khong co so nao thoa man)";
    }
    cout << "\n";
}

// 5. Thêm một phần tử vào vị trí k (0 <= k <= n)
void themPhanTu(double*& a, int& n, double x, int k) {
    if (k < 0 || k > n) {
        cout << "Vi tri k khong hop le!\n";
        return;
    }

    double* b = new double[n + 1];
    for (int i = 0; i < k; ++i) {
        b[i] = a[i];
    }
    b[k] = x;
    for (int i = k; i < n; ++i) {
        b[i + 1] = a[i];
    }

    delete[] a;
    a = b;
    ++n;
}

// 6. Xóa phần tử ở vị trí k (0 <= k < n)
void xoaPhanTu(double*& a, int& n, int k) {
    if (a == nullptr || n <= 0) {
        cout << "Mang rong, khong the xoa!\n";
        return;
    }
    if (k < 0 || k >= n) {
        cout << "Vi tri k khong hop le!\n";
        return;
    }

    if (n == 1) {
        delete[] a;
        a = nullptr;
        n = 0;
        return;
    }

    double* b = new double[n - 1];
    for (int i = 0; i < k; ++i) {
        b[i] = a[i];
    }
    for (int i = k + 1; i < n; ++i) {
        b[i - 1] = a[i];
    }

    delete[] a;
    a = b;
    --n;
}

int main() {
    double* a = nullptr;
    int n = 0;
    int chon;

    do {
        cout << "\n================ MENU QUAN LY MANG DONG ================\n";
        cout << "1. Nhap mang\n";
        cout << "2. Xuat mang\n";
        cout << "3. In cac phan tu am\n";
        cout << "4. In cac so co phan nguyen la so nguyen to\n";
        cout << "5. Them mot phan tu vao vi tri k\n";
        cout << "6. Xoa phan tu o vi tri k\n";
        cout << "0. Thoat\n";
        cout << "========================================================\n";
        cout << "Chon chuc nang: ";

        if (!(cin >> chon)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            chon = -1;
        }

        if ((chon >= 2 && chon <= 4 || chon == 6) && (a == nullptr || n == 0)) {
            cout << "Mang dang rong. Vui long nhap mang truoc (chuc nang 1)!\n";
            continue;
        }

        switch (chon) {
            case 1:
                nhapMang(a, n);
                break;
            case 2:
                xuatMang(a, n);
                break;
            case 3:
                inPhanTuAm(a, n);
                break;
            case 4:
                inPhanNguyenNguyenTo(a, n);
                break;
            case 5: {
                double x = nhapSoThuc("Nhap gia tri can them: ");
                string prompt = "Nhap vi tri k (0 - " + to_string(n) + "): ";
                int k = nhapSoNguyen(prompt, 0, n);
                themPhanTu(a, n, x, k);
                cout << "Da them phan tu thanh cong!\n";
                xuatMang(a, n);
                break;
            }
            case 6: {
                string prompt = "Nhap vi tri k can xoa (0 - " + to_string(n - 1) + "): ";
                int k = nhapSoNguyen(prompt, 0, n - 1);
                xoaPhanTu(a, n, k);
                cout << "Da xoa phan tu thanh cong!\n";
                xuatMang(a, n);
                break;
            }
            case 0:
                cout << "Da thoat chuong trinh.\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long chon lai!\n";
                break;
        }
    } while (chon != 0);

    delete[] a;
    a = nullptr;

    return 0;
}
