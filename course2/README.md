# PWN Course 2 Labs

第二堂課建議主軸是「保護機制不只是名詞，而是會改變 exploit 流程」。這裡放兩個 LAB：

| Lab | 核心概念 | 保護設定 | 成功條件 |
| --- | --- | --- | --- |
| 1. PIE + Data Control + ret2win | PIE base、變數控制、runtime `win()` 位址 | PIE on、NX on、Canary off | 覆寫 `magic` 取得 leak，計算 PIE base 後 ret2win |
| 2. Canary Bypass | Canary 位置、raw leak、保留 canary | PIE off、NX on、Canary on | 洩漏 canary，payload 原樣放回後 ret2win |

## 建置

```bash
make course2
make protections
```

單獨建置：

```bash
make course2-lab1
make course2-lab2
```

## Stack 顯示

兩題都沿用共用的 stack table。直接執行會顯示 buffer、saved RBP、saved return address；Lab 1 會額外標出 `MAGIC`，Lab 2 會額外標出 `CANARY`。

官方 exploit 會設定 `STACKVIEW=0`，避免靠教學用 stack table 直接取答案：

```bash
cd course2/lab1-pie-data-ret2win
actf python exp.py

cd ../lab2-canary-bypass
actf python exp.py
```

如果環境沒有 `actf`，也可以直接用專案 venv：

```bash
source ../../.venv/bin/activate
python exp.py
```

## 課程順序建議

先用 Lab 1 串起 PIE 與 ret2win：`win()` offset 不變，但 runtime address 會變，所以需要一個同 binary 的 code leak。這題的 gate 讓學生先看到「只改區域變數，不碰 return address」也能改變控制流程。

再進 Lab 2 講 Canary：直接 overflow 會在函式返回前被擋下，但如果先 leak canary 並原樣放回，Canary 只能確認「中間那 8 bytes 是否被改壞」，無法阻止後面的 saved RIP 被控制。
