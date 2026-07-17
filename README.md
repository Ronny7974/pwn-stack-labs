# PWN Stack Labs

這是一套給第一次接觸 PWN 的 x86-64 Linux 教材。`course1/` 放第一次課的 Stack / ret2win LAB；`course2/` 放第二堂課用的 PIE / Canary LAB。

## 第一次課 LAB

| Lab | 核心概念 | 保護設定 | 成功條件 |
| --- | --- | --- | --- |
| 1. Data-only Overflow | Buffer 與相鄰區域變數 | Canary off、PIE off、NX on | 覆寫 `unlocked` 後取得 Flag |
| 2. ret2win | Saved return address、`ret`、little-endian | Canary off、PIE off、NX on | 將返回位址改成 `win()` |

## 第二堂課 LAB

| Lab | 核心概念 | 保護設定 | 成功條件 |
| --- | --- | --- | --- |
| Course 2 Lab 1 | PIE、變數控制、ret2win | Canary off、PIE on、NX on | 改 `magic` 取得 code leak，計算 PIE base 後打 `win()` |
| Course 2 Lab 2 | Canary leak、Canary restore、ret2win | Canary on、PIE off、NX on | 洩漏 Canary，payload 原樣放回後 ret2win |

第二堂課的講義入口在 `course2/README.md`。

## 環境與建置

預期環境為 x86-64 Linux、GCC、GNU GDB。建議在專案根目錄操作：

```bash
make
make course1
make course2
make protections
```

Flag 可用環境變數替換；未設定時會顯示教材用 Flag：

```bash
FLAG='FLAG{classroom_demo}' ./build/lab1
```

## 執行檔內建 Stack 顯示

直接執行 Lab 時，程式會在每次輸入後印出目前 Stack frame。表格由高位址往低位址列出，會標出 buffer、Saved RBP、Saved return address；資料控制題會額外標出目標變數，Canary 題會額外標 `CANARY`，並比對它是否仍等於 `%fs:0x28`。

官方 exploit 會用一般 challenge 模式關掉教學顯示：

```bash
STACKVIEW=0 ./build/course2-lab1
```
