# Báo Cáo Lab 01 – C++ (Tách Tệp, Namespace, Nạp Chồng, `const&`, `vector`/`string` & File)

**Thư mục bài làm:** `BH-BT-3` (`order.h`, `order.cpp`, `receipt_tools.h`, `receipt_tools.cpp`, `main.cpp`)
**Lệnh build & chạy:** `g++ -std=c++17 -Wall -Wextra main.cpp order.cpp receipt_tools.cpp -o till; .\till`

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

---

## Phần 5: Hai công cụ của thư viện chuẩn: `vector` và `string`

- **Checkpoint 5A (`addAll`):** Chạy ra:
  - `4 prices`
  - `Items: 4, total: 121000 đồng`
  - `false`
  - `Items: 4, total: 121000 đồng`
  - Lô `{32000, -29000}` bị từ chối toàn bộ ở vòng kiểm tra đầu (kể cả `32000` đứng trước), nên đơn giữ nguyên.
- **Checkpoint 5B (`std::string`):** In ra `Served by Lan. Cảm ơn!` và `true false`.
- **Thí nghiệm 5 (`std::string s = "Served by " + "Lan";`):** Lỗi ở giai đoạn **biên dịch**: `error: invalid operands of types 'const char [11]' and 'const char [4]' to binary 'operator+'`. Ít nhất một vế của `+` phải là `std::string`; hai chuỗi literal kiểu `const char[]` không cộng trực tiếp được.
- **Vì sao `addAll` nhận `const std::vector<int>&` thay vì `std::vector<int>`?**
  - Truyền theo giá trị (`std::vector<int>`) sẽ phải cấp phát vùng nhớ động mới và sao chép toàn bộ phần tử trong `vector` mỗi lần gọi hàm, gây tốn bộ nhớ và thời gian tuyến tính theo số món.
  - Ngoài ra, truyền theo giá trị làm mất hai lời hứa của `const&`: không còn lời hứa **không sao chép** (`&`) và mất lời hứa **không sửa** (`const`) ở chữ ký hàm.

---

## Phần 6: Biên lai: tệp bạn mở và phải đóng

- **Nhận xét code đầu của Lan (6.2):** **Không duyệt (approve).** Khi `order.total < 50000`, hàm `return true;` sớm trước `std::fclose(file);`, làm tệp không được đóng ở nhánh này.
- **Checkpoint 6A (bản lỗi):** Bàn 3 in đủ 3 dòng `(3 lines)`; bàn 5 trống `(0 lines)` dù `writeReceipt` trả `true` và hai lệnh `fputs` đã chạy.
- **6.3 Điều tra:**
  - Bàn 5 (`total = 29000 < 50000`) đi vào nhánh `if (order.total < 50000)` và `return true;` sớm, bỏ qua lệnh `std::fclose(file);`.
  - Hai dòng chữ do `fputs` ghi vẫn nằm trong **bộ đệm (buffer)** ở bộ nhớ chương trình, chưa được xả (flush) xuống đĩa trước khi `showFile` mở lại tệp để đọc.
  - **Vì sao máy tính tiền chạy cả ngày vẫn bị ảnh hưởng?** Chương trình máy tính tiền chạy liên tục cả ngày không kết thúc ngay, nên hệ điều hành không tự đóng các tệp còn mở. Biên lai in ra ngay sau khi ghi bị trống/thiếu dòng, dữ liệu trong bộ đệm có thể mất nếu mất điện hoặc treo phần mềm, và việc rò rỉ file handle liên tục sẽ làm cạn giới hạn số tệp mở của hệ điều hành.
- **6.4 Sửa lỗi & Checkpoint 6B:** Đưa `if (order.total >= 50000)` chỉ bọc lệnh ghi dấu tích điểm để chỉ còn **một đường thoát** đi qua `std::fclose(file);`. Chạy lại ra bàn 3 `(3 lines)` và bàn 5 `(2 lines)`.
- **Thí nghiệm 6 (`no_such_dir/r.txt`):** Với kiểm tra `if (file == nullptr) return false;`, hàm trả về `false` và chương trình không sập. Nếu bỏ kiểm tra `nullptr`, `fopen` trả `nullptr` và chương trình sập (Segmentation fault / mã thoát 139) khi `fputs` ghi vào con trỏ rỗng.
- **Trả lời câu hỏi Phần 6:**
  - **(a) Hai trường hợp `fclose` dễ bị bỏ sót trong hàm có nhiều `return`:** (1) Nhánh `return` sớm theo điều kiện nghiệp vụ (như `order.total < 50000` quên đóng tệp trước `return true`); (2) Nhánh `return false` khi phát hiện lỗi dữ liệu hoặc lỗi ghi ở giữa hàm sau khi đã `fopen` thành công.
  - **(b) Vì sao phải kiểm tra kết quả của `fopen` trước mọi thao tác ghi?** Vì khi mở tệp thất bại (thư mục không tồn tại, thiếu quyền ghi, sai đường dẫn), `fopen` trả về `nullptr`. Truyền `nullptr` vào `fputs` hay `fclose` gây hành vi không xác định (undefined behavior) và làm sập chương trình.

---

## Phần 7: Thử thách tổng hợp

- **Thử thách A (`receipt_tools.h`, `receipt_tools.cpp`):** Tạo module thứ hai với include guard `KMIN_RECEIPT_TOOLS_H`, `namespace kmin`, khai báo `std::string stampLine(int stamps);` trong `.h` (không `using namespace std;`, không thân hàm) và định nghĩa trong `.cpp`. Build 3 tệp bằng `g++ -std=c++17 -Wall -Wextra main.cpp order.cpp receipt_tools.cpp -o till` không cảnh báo, chạy in ra `Loyalty stamps: 3`.
- **Thử thách B (`writeNote`):** Kiểm tra `text.empty()` để trả `false` trước khi mở tệp; mở tệp và kiểm tra `nullptr`; ghi `text` kèm `'\n'`; luôn `std::fclose(file)` trước khi trả `true`. Kết quả chạy: `writeNote("note.txt", "Served by Lan. Cảm ơn!")` in dòng đó và `(1 lines)`; `writeNote("note2.txt", "")` trả `false` và không tạo `note2.txt`.
- **Thử thách C (Đọc báo cáo trình biên dịch/liên kết):**
  - **Thông báo 1:**
    - *(i) Giai đoạn:* **Liên kết** (`ld`).
    - *(ii) Nguyên nhân:* `main.cpp` gọi `kmin::writeReceipt(const kmin::Order&, const char*)` (đã có khai báo), nhưng trình liên kết không tìm thấy định nghĩa hàm (chưa định nghĩa trong `order.cpp`, sai chữ ký, hoặc thiếu `order.cpp`/`order.o` trong lệnh build).
    - *(iii) Cách sửa:* Định nghĩa đầy đủ hàm đúng chữ ký trong `namespace kmin` ở `order.cpp` và đưa đủ `order.cpp` vào lệnh `g++`.
  - **Thông báo 2:**
    - *(i) Giai đoạn:* **Biên dịch**.
    - *(ii) Nguyên nhân:* Tại `main.cpp:5:18`, gọi `addItem` với 4 đối số `(kmin::Order&, int, int, int)`, trong khi `order.h` chỉ có 2 bản nạp chồng nhận 2 hoặc 3 đối số.
    - *(iii) Cách sửa:* Sửa lời gọi trong `main.cpp` thành 2 hoặc 3 đối số cho khớp khai báo (hoặc bổ sung bản nạp chồng 4 tham số ở `.h` và `.cpp` nếu cần).
  - **Thông báo 3:**
    - *(i) Giai đoạn:* **Liên kết** (`ld`).
    - *(ii) Nguyên nhân:* Hàm `stampLine(int)` bị định nghĩa ở cả `main.cpp` và `other.cpp` (vi phạm quy tắc một định nghĩa), thường do đặt luôn phần thân hàm trong tệp `.h` rồi `#include` vào nhiều `.cpp`.
    - *(iii) Cách sửa:* Chỉ giữ khai báo hàm trong `.h`, chuyển phần thân hàm vào duy nhất một tệp `.cpp` (như `receipt_tools.cpp`), rồi build lại.
