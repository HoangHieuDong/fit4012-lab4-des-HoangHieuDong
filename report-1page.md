# Report 1 page - Lab 4 DES / TripleDES

## Mục tiêu

Triển khai thuật toán DES hoàn chỉnh với chức năng encrypt và decrypt, mở rộng thêm TripleDES, hỗ trợ xử lý nhiều block 64-bit và padding zero.

## Cách làm / Method

- Sửa `des.cpp` để chương trình đọc mode và dữ liệu từ `stdin`.
- Định nghĩa lớp `KeyGenerator` để tạo 16 round key từ khóa 64-bit bằng PC-1, dịch vòng trái và PC-2.
- Xây dựng lớp `DES` với 16 vòng Feistel, mở rộng 32-bit lên 48-bit, XOR với round key, thay thế bằng S-box và hoán vị cuối cùng.
- Thêm hàm `desEncrypt` / `desDecrypt` xử lý block, `tripleDESEncrypt` / `tripleDESDecrypt` để thực hiện DES-3 theo chuỗi E(K3, D(K2, E(K1, P))) và ngược lại.
- Hỗ trợ multi-block: chia dữ liệu nhị phân ra block 64-bit, áp dụng zero padding cho block cuối nếu cần.

## Kết quả / Result

- `des.cpp` hiện hỗ trợ:
  - Mode 1: DES encrypt multi-block với zero padding
  - Mode 2: DES decrypt multi-block
  - Mode 3: TripleDES encrypt
  - Mode 4: TripleDES decrypt
- Đã thêm 5 test shell:
  - sample DES vector
  - round-trip encrypt -> decrypt
  - multi-block padding
  - tamper negative test
  - wrong key negative test

## Kết luận / Conclusion

- Đã hoàn thiện logic DES cơ bản và mở rộng TripleDES theo yêu cầu bài lab.
- Zero padding đã được sử dụng để đơn giản hóa xử lý multi-block.
- Hạn chế: zero padding không phân biệt được dữ liệu có hậu tố `0`; trong thực tế nên dùng padding chuẩn như PKCS.
- Có thể mở rộng thêm: kiểm tra độ dài input hợp lệ, hỗ trợ hex hoặc file input, và nâng cấp lên TripleDES CBC cho an toàn hơn.
