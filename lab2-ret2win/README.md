# Lab 2 — ret2win

## 目標

找出從 `buffer` 到 Saved return address 的距離，將返回位址改成 `win()`。

## 觀察重點

- `call` 放入 Stack 的返回位址位於 `$rbp+8`。
- `ret` 會把 Stack 上的 8 bytes 取入 RIP。
- x86-64 位址在 payload 中使用 little-endian。
- 此關不要求 shellcode；NX 保持開啟。

直接執行 `build/lab2` 時，程式會在輸入後印出 Stack 狀態。當 payload 正確時，可以看到 Saved return address 被改成 `win()` 的位址。

提示：Offset 可以直接由位址相減得到，不需要一開始就引入 cyclic pattern。
