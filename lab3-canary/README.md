# Lab 3 — Canary

## 目標

先觀察錯誤的 overflow 如何觸發 `__stack_chk_fail`，再從同一個 process 洩漏 Canary、原樣放回並完成 ret2win。

## 觀察重點

- Function prologue 從 `%fs:0x28` 取得 process 的 Canary。
- Stack 上保存的是 Canary 的副本，返回前會再比較一次。
- Canary 的最低位元組通常是 `00`。
- 不同 process 的 Canary 不應假設相同；洩漏與使用必須發生在同一個 process。
- 本關故意洩漏 48 bytes：32-byte buffer、8-byte padding、8-byte Canary。

直接執行 `build/lab3` 時，程式會在兩次輸入後各印一次 Stack 狀態。Canary 會被特別標出，並顯示它是否仍與 `%fs:0x28` 相同。

## GDB 起點

```bash
gdb -q -x gdb/lab3.gdb build/lab3
```

```gdb
run
lab3stack
x/gx $fs_base+0x28
x/gx $rbp-8
disassemble /r vulnerable
continue
# 輸入 31 個 A 再按 Enter，合計 32 bytes
lab3stack
continue
lab3stack
continue
# 先故意輸入過長資料觀察 Canary 被改掉
lab3stack
continue
```

完成 crash 示範後重新 `run`。正式解題時先接收 48-byte raw leak，再建構：

```text
[40 bytes padding][8-byte original Canary][8-byte saved RBP][win address]
```
