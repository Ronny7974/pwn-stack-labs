# Course 2 Lab 2: Canary Bypass

這題聚焦在 Stack Canary：先利用 raw over-read 洩漏 canary，再在 overflow payload 中把 canary 原樣放回去，最後 ret2win。

## 學習目標

- 觀察 canary 位於 local buffer 與 saved RBP / saved RIP 之間。
- 理解 canary 的最低 byte 通常是 `0x00`，為什麼字串輸出常常不適合直接洩漏它。
- 練習 raw bytes 洩漏、解析 little-endian canary。
- overflow 時保留 canary，繞過 `__stack_chk_fail`。

## 建置與執行

```bash
make course2-lab2
cd course2/lab2-canary-bypass
./lab2
```

保護設定應該是：

- PIE off
- NX on
- Canary on

直接執行時會印出 stack table，並標出 `CANARY` 是否仍等於 `%fs:0x28`。若要用一般 challenge 模式測試 exploit：

```bash
STACKVIEW=0 ./lab2
```

## 解題方向

第一段輸入剛好填滿 32-byte buffer。接著程式會從 buffer 起點 raw 輸出 48 bytes，內容包含：

```text
buffer[32] + padding[8] + canary[8]
```

第二段 payload 要把 canary 放回原位：

```text
padding_to_canary + leaked_canary + fake_saved_rbp + address_of_win
```

官方 exploit：

```bash
actf python exp.py
```

或使用專案 venv：

```bash
source ../../.venv/bin/activate
python exp.py
```
