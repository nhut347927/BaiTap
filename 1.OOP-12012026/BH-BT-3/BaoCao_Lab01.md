# Báo Cáo Lab 01 – C++ (Tách Tệp, Namespace, Nạp Chồng & `const&`)

**Thư mục bài làm:** `BH-BT-3` (`order.h`, `order.cpp`, `main.cpp`)
**Lệnh build & chạy:** `g++ -std=c++17 -Wall -Wextra main.cpp order.cpp -o till; .\till`

---

## Phần 1: Tách thành ba tệp

- **Checkpoint 1A:** Chạy ra `Items: 2, total: 67000 đồng`. `order.h` không có trong lệnh `g++` vì bộ tiền xử lý tự dán nội dung `order.h` vào `main.cpp` và `order.cpp` trước khi biên dịch; `g++` chỉ nhận các tệp `.cpp`.
- **Checkpoint 1B:** Lệnh `-c` tạo `main.o` và `order.o`; lệnh `g++ main.o order.o -o till` liên kết hai tệp `.o` thành `till.exe`.
- **Thí nghiệm 1A (bỏ `order.cpp`):** Lỗi ở giai đoạn **liên kết** (`undefined reference to addItem(Order&, int)`). `main.cpp` vẫn biên dịch được nhờ đã có khai báo trong `order.h`.
- **Thí nghiệm 1B (xóa khai báo `removeItem` trong `order.h`):** Lỗi ở giai đoạn **biên dịch** (`main.cpp:10:5: error: 'removeItem' was not declared in this scope`). Khác với 1A: 1A lỗi liên kết (không có số dòng/cột nguồn), còn 1B lỗi biên dịch (có tên file, dòng, cột).
- **Thí nghiệm 1C (include guard):** Có guard thì `#include "order.h"` 2 lần vẫn chạy bình thường; xóa guard bị lỗi **biên dịch** `redefinition of 'struct Order'`.
- **Thí nghiệm 1D (định nghĩa hàm `twice` trong `order.h`):** Lỗi ở giai đoạn **liên kết** `multiple definition of 'twice(int)'` (guard không cứu được vì `main.cpp` và `order.cpp` mỗi tệp nhận một bản dán riêng).

**Tóm tắt 4 loại lỗi:**
- `not declared`: Lỗi **biên dịch**, do **thiếu khai báo** định danh trong phạm vi hiện tại.
- `undefined reference`: Lỗi **liên kết**, do đã khai báo nhưng **thiếu định nghĩa** (chưa nối `.cpp`/`.o`).
- `multiple definition`: Lỗi **liên kết**, do **thừa định nghĩa** ở từ 2 tệp `.o` trở lên.
- `redefinition`: Lỗi **biên dịch**, do **thừa định nghĩa** lặp lại trong cùng 1 tệp nguồn (thường do thiếu include guard).

---

## Phần 2: Không gian tên `kmin`

- **Checkpoint 2:** Bọc code vào `namespace kmin` và gọi `kmin::Order`, `kmin::addItem`, chạy ra `Items: 2, total: 67000 đồng`.
- **Thí nghiệm 2 (bỏ `kmin::` trước `Order`):** Lỗi ở giai đoạn **biên dịch** (`'Order' was not declared in this scope; did you mean 'kmin::Order'?`), kéo theo lỗi `'order' was not declared` ở dòng sau.
- **Vì sao không viết `using namespace std;` trong file `.h`:** Vì tệp `.h` được dán nguyên văn vào mọi tệp `.cpp` include nó, làm tràn toàn bộ tên trong `std` ra phạm vi toàn cục của các `.cpp` đó, dễ gây xung đột tên và không tắt được từ bên ngoài.

---

## Phần 3: Nạp chồng `addItem`

### 3.1 Bảng dự đoán (từ `kmin::Order order{0, 0};`)

| # | Lời gọi | Hàm được chọn | Kết quả sau lời gọi |
| --- | --- | --- | --- |
| 1 | `addItem(order, 32000)` | `addItem(Order&, int)` | `itemCount = 1`, `total = 32000` |
| 2 | `addItem(order, 25000, 2)` | `addItem(Order&, int, int)` | `itemCount = 2`, `total = 50000` |
| 3 | `addItem(order)` | Không khớp (lỗi biên dịch) | Lỗi biên dịch |
| 4 | `addItem(order, 2, 32000)` | `addItem(Order&, int, int)` | `itemCount = 32000`, `total = 64000` |

### Kết quả thực hành & trả lời câu hỏi

- **Checkpoint 3:** Chạy ra `Items: 3, total: 82000 đồng` (lời gọi `addItem(order, 29000, 0)` bị từ chối).
- **Thí nghiệm 3A (`kmin::addItem(order);`):** Lỗi **biên dịch** `no matching function for call to 'addItem(kmin::Order&)'`, trình biên dịch liệt kê 2 `candidate` (cần 2 hoặc 3 đối số).
- **Thí nghiệm 3B (`kmin::addItem(order, 2, 32000);`):** Biên dịch không cảnh báo và in ra `Items: 32000, total: 64000 đồng` do hai tham số cùng kiểu `int`.
- **(a) Cách thiết kế để tránh đảo `price` và `quantity`:** Tách thành 2 kiểu riêng (`struct Price { int value; };`, `struct Quantity { int value; };`) hoặc gom vào `struct LineItem { int unitPrice; int quantity; };` để trình biên dịch báo lỗi ngay nếu truyền ngược; hoặc đặt tên hàm riêng như `addItems`.
- **(b) Hoàn tiền có nên nạp chồng `addItem` với số lượng âm không?** Không nên. Vì số dương và số âm cùng kiểu `int` (không phải nạp chồng khác chữ ký), lại trái nghĩa *thêm món* và làm mất lớp kiểm tra từ chối `quantity <= 0` khi nhập sai; nên tách thành hàm riêng như `removeItem` hoặc `refundItem`.

---

## Phần 4: Truyền tham chiếu hằng `const&`

- **Checkpoint 4A (`kmin::describe`):** Bọc chuỗi mô tả vào `describe(const Order& order)`, chạy ra `Items: 3, total: 82000 đồng`.
- **Thí nghiệm 4A (ghi `order.itemCount = 0;` trong `describe`):** Lỗi xảy ra ngay lúc **biên dịch**: `error: assignment of member 'kmin::Order::itemCount' in read-only object`.
- **Checkpoint 4B (`check(order, order, order)`):**
  - `copy is original: false` (truyền theo giá trị tạo bản sao ở địa chỉ khác).
  - `borrowed is original: true` (`const&` tham chiếu trực tiếp đến biến gốc của bên gọi).
- **Thí nghiệm 4B (`addShotCopy` vs `addShotShared`):** Kết quả `Items: 2, total: 34000 đồng` — chỉ có **1 shot** từ `addShotShared` (`Order&`) được thêm; hai lần gọi `addShotCopy` (`Order`) chỉ sửa bản sao rồi mất đi mà trình biên dịch không cảnh báo.
- **Hai lời hứa của `const&` với bên gọi:**
  1. **Không sửa (`const`):** Hàm chỉ đọc dữ liệu, không làm thay đổi đối tượng gốc.
  2. **Không sao chép (`&`):** Dùng trực tiếp đối tượng gốc qua tham chiếu, tránh tốn chi phí sao chép.
- **Với kiểu `int`, có nên viết `const int&` không?** **Không nên.** `int` rất nhỏ (4 byte), sao chép trực tiếp vào thanh ghi nhanh hơn việc truyền địa chỉ tham chiếu (8 byte trên 64-bit) rồi phải đọc gián tiếp qua bộ nhớ.
