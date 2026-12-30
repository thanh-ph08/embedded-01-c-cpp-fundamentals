# Lab 03: Từ khóa `volatile` và `const`

- Bài học HTML (VI ⇄ EN): https://thanh-ph08.github.io/embedded-01-c-cpp-fundamentals/03-volatile-const.html

## Soi tận mắt Assembly ở `-O0` vs `-O2` (PowerShell)

```powershell
gcc -std=c11 -Wall -Wextra -O0 -c volatile_lab.c -o lab_o0.o
objdump -d lab_o0.o | Select-String -Context 0,12 "wait_flag_"

gcc -std=c11 -Wall -Wextra -O2 -c volatile_lab.c -o lab_o2.o
objdump -d lab_o2.o | Select-String -Context 0,12 "wait_flag_"
```

> Ở `-O2`, bạn sẽ thấy `wait_flag_broken` tự nhảy về chính nó (`jmp`) mà **không đọc lại bộ nhớ**, còn `wait_flag_safe` vẫn có lệnh `mov` đọc `g_safe_flag` mỗi vòng!
