# PWN Stack Labs

這是一套給第一次接觸 PWN 的 x86-64 Linux 教材。

## Lab 路線

| Lab | 核心概念 | 保護設定 | 成功條件 |
| --- | --- | --- | --- |
| 1. Data-only Overflow | Buffer 與相鄰區域變數 | Canary off、PIE off、NX on | 覆寫 `unlocked` 後取得 Flag |
| 2. ret2win | Saved return address、`ret`、little-endian | Canary off、PIE off、NX on | 將返回位址改成 `win()` |
| 3. Canary | TLS Canary、`__stack_chk_fail`、資訊洩漏 | Canary on、PIE off、NX on | 洩漏並原樣放回 Canary，再 ret2win |

Lab 3 刻意使用 raw over-read 洩漏 Canary，而不是再引入 format string，讓課程焦點留在 Stack Canary。

## 環境與建置

預期環境為 x86-64 Linux、GCC、GNU GDB。建議在專案根目錄操作：

執行：

Flag 可用環境變數替換；未設定時會顯示教材用 Flag：

```bash
FLAG='FLAG{classroom_demo}' ./build/lab1
```

## 執行檔內建 Stack 顯示

直接執行 Lab 時，程式會在每次輸入後印出目前 `vulnerable()` 的 Stack frame。表格由高位址往低位址列出，會標出 buffer、Saved RBP、Saved return address；Lab 1 額外標 `UNLOCKED`，Lab 3 額外標 `CANARY`，並比對它是否仍等於 `%fs:0x28`。
