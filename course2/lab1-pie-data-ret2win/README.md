# Course 2 Lab 1: PIE + Data Control + ret2win

這題把第二堂課的 PIE 放在 ret2win 前面：學生不能直接把 `win()` 寫成固定地址，必須先利用變數控制打開 gate，取得一個 PIE 內的位址洩漏，再回推 `win()` 的 runtime address。

## 學習目標

- 觀察 PIE 開啟後，程式碼位址每次執行都會變。
- 用 buffer 的 subobject overflow 覆寫相鄰變數 `magic`。
- 由 `main` 洩漏計算 PIE base：`base = leaked_main - offset(main)`。
- 在 NX 開啟、Canary 關閉的情況下做 ret2win。

## 建置與執行

```bash
make course2-lab1
cd course2/lab1-pie-data-ret2win
./lab1
```

保護設定應該是：

- PIE on
- NX on
- Canary off

直接執行時會印出 stack table。若要用一般 challenge 模式測試 exploit，可關掉教學顯示：

```bash
STACKVIEW=0 ./lab1
```

## 解題方向

第一段輸入會讀 32 bytes 到 `state.name`，但 `name` 只有 24 bytes；後 8 bytes 會蓋到 `magic`。把它改成 `0x1337c0decafebeef` 後，程式會印出 `main` 的 runtime address。

第二段輸入會 overflow 32-byte buffer。此 binary 沒有 canary，所以 payload 形狀是：

```text
padding_to_saved_rip + runtime_address_of_win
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
