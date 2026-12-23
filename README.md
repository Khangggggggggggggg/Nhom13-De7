# Hướng dẫn chạy chương trình

## 1. Yêu cầu

- Visual Studio 2026 (workload "Desktop development with C++").
- Python 3 và thư viện matplotlib (chỉ cần khi vẽ biểu đồ).

## 2. Cài đặt

1. Cài Visual Studio 2026, chọn workload "Desktop development with C++".
2. Cài Python 3 từ python.org (tick "Add Python to PATH").
3. Cài matplotlib:

   ```
   pip install matplotlib
   ```

## 3. Chạy chương trình C++

Giữ nguyên cấu trúc thư mục `source/bst`, `source/avl`, `source/treap`. Làm lần lượt cho từng cây (BST, AVL, Treap):

1. Chuột phải vào file `.cpp` của cây đó, chọn **Open with → Microsoft Visual Studio 2026**.
   Nếu Visual Studio không cho chạy (không có project), chọn **File → New → Project from Existing Code** rồi thêm file `.cpp` đó vào.
2. Chọn cấu hình **Release** và nền tảng **x64**.
3. Bấm **Ctrl + F5** để chạy.
4. Nhập theo yêu cầu của chương trình:
   - `Nhap n (so khoa)`: số khóa, ví dụ 50000.
   - `Chon bo`: `1` là dữ liệu ngẫu nhiên, `2` là dữ liệu tăng dần.
5. Chương trình tự sinh dữ liệu, chạy 1 lần và in ra thời gian tổng (chèn + tìm, ms) cùng chiều cao cây. Kết quả được ghi nối vào `Dữ liệu thực nghiệm/ketqua.csv` (thư mục và file tự tạo nếu chưa có).
6. Chương trình hỏi `Chay tiep? (1 = co, 0 = thoat)`. Nhập `1` để đổi n hoặc đổi bộ dữ liệu, nhập `0` để thoát.

Chạy đủ các mức n và cả 2 bộ dữ liệu cho từng cây.

**Lưu ý:** BST với dữ liệu tăng dần chạy rất lâu khi n lớn. Với n > 50000 chương trình báo thời gian dự kiến và hỏi xác nhận (`1` = chạy, `0` = bỏ qua).

## 4. Vẽ biểu đồ

1. Chạy trong thư mục `source/`:

   ```
   python "Ve do thi.py"
   ```

2. Kết quả nằm trong `Dữ liệu thực nghiệm/`:
   - `hinh/thoi_gian_random.png` và `hinh/thoi_gian_increasing.png`: biểu đồ thời gian tổng theo số nút n.
   - `tongket.csv`: thời gian tổng theo từng cây, bộ dữ liệu và n.

Nếu muốn chạy lại từ đầu, xóa `Dữ liệu thực nghiệm/ketqua.csv` trước khi chạy.
