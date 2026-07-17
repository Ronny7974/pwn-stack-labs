# Lab 1 — Data-only Overflow

## 目標

讓程式輸出 Flag，但不覆寫 Saved RBP 或 Saved return address。

## 觀察重點

- `name` 與 `unlocked` 在同一個 Stack frame 內如何排列。
- `read()` 接受的長度為整個 struct 大小，但目的地從較小的 `name` 開始。
- Crash 不是 Buffer Overflow 的必要結果；破壞資料本身就可能改變程式邏輯。

直接執行 `build/lab1` 時，程式會在輸入後印出 Stack 狀態，並標出 `buffer`、`UNLOCKED`、Saved RBP 與 Saved return address。

提示：先計算兩個欄位位址之間相差多少 bytes。
