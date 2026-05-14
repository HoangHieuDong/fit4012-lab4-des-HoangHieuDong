[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/BJH8GGf3)
# FIT4012 - Lab 4: DES / TripleDES

Repo này đã được hoàn thiện để:
- triển khai DES encrypt/decrypt với 16 round key
- hỗ trợ multi-block 64-bit với zero padding
- hỗ trợ TripleDES encrypt/decrypt
- bổ sung 5 test shell cho các trường hợp đúng và sai

## 1. Cấu trúc repo

```text
.
├── .github/
│   ├── scripts/
│   │   └── check_submission.sh
│   └── workflows/
│       └── ci.yml
├── logs/
│   ├── .gitkeep
│   └── README.md
├── scripts/
│   └── run_sample.sh
├── tests/
│   ├── test_des_sample.sh
│   ├── test_encrypt_decrypt_roundtrip.sh
│   ├── test_multiblock_padding.sh
│   ├── test_tamper_negative.sh
│   └── test_wrong_key_negative.sh
├── .gitignore
├── CMakeLists.txt
├── Makefile
├── README.md
├── des.cpp
└── report-1page.md
```

## 2. Cách chạy chương trình

### Dùng Makefile

```bash
make clean
make
./des
```

### Biên dịch trực tiếp

```bash
g++ -std=c++17 -Wall -Wextra -pedantic des.cpp -o des
./des
```

### Dùng CMake

```bash
cmake -S . -B build
cmake --build build
./build/des
```

## 3. Input / Đầu vào

Chương trình đọc từ `stdin` theo định dạng:
1. `mode`
   - `1` = DES encrypt
   - `2` = DES decrypt
   - `3` = TripleDES encrypt
   - `4` = TripleDES decrypt
2. Chuỗi nhị phân (plaintext hoặc ciphertext)
3. Khóa 64-bit hoặc 3 khóa 64-bit cho TripleDES

Ví dụ:
```bash
printf "1 %s %s\n" "<plaintext-bitstring>" "<64-bit-key>" | ./des
```

## 4. Output / Đầu ra

Kết quả cuối cùng được in ra dưới dạng chuỗi nhị phân duy nhất.
- Mode 1: ciphertext nhị phân
- Mode 2: plaintext nhị phân
- Mode 3: TripleDES ciphertext nhị phân
- Mode 4: TripleDES plaintext nhị phân

## 5. Padding đang dùng

- Dữ liệu được chia thành block 64-bit.
- Nếu block cuối thiếu bit, zero padding được thêm vào bên phải để đủ 64 bit.
- Zero padding đơn giản nhưng không phân biệt được dữ liệu kết thúc bằng nhiều bit `0`.
- Cách này phù hợp cho bài học DES, không phải giải pháp an toàn trong thực tế.

## 6. Tests

Đã hoàn thiện 5 test shell mẫu:
- `tests/test_des_sample.sh`
- `tests/test_encrypt_decrypt_roundtrip.sh`
- `tests/test_multiblock_padding.sh`
- `tests/test_tamper_negative.sh`
- `tests/test_wrong_key_negative.sh`

Chạy test:
```bash
bash tests/test_des_sample.sh
bash tests/test_encrypt_decrypt_roundtrip.sh
bash tests/test_multiblock_padding.sh
bash tests/test_tamper_negative.sh
bash tests/test_wrong_key_negative.sh
```

## 7. Logs

Thư mục `logs/` dùng để lưu minh chứng chạy chương trình và kết quả test.

## 8. Lưu ý

- `des.cpp` đã được hoàn thiện theo đề bài.
- Chương trình hỗ trợ DES, TripleDES, decrypt và xử lý nhiều block.
- Nếu cần, có thể mở rộng thêm kiểm tra đầu vào hoặc padding chuẩn PKCS.
