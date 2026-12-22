# Singly Linked List in C

以 C 語言重構並模組化封裝單向鏈結串列資料結構，將介面宣告（linked_list.h）、核心實作（linked_list.c）與測試驗證（test_linked_list.c）解耦，提升程式碼可讀性與維護性，並透過獨立測試程式驗證基礎指標操作與功能穩定性。

## 專案架構

- `linked_list.h`：`Node` 定義資料結構與對外公開的 API 介面宣告。
- `linked_list.c`：核心資料結構操作之完整實作(不含 `main()` 的函式庫)。
- `test_linked_list.c`：獨立測試程式(使用 `assert` 驗證函式行為的測試程式)，用於驗證函式庫功能正確性。

## 功能

- 建立與插入：`insert_at_head`、`insert_at_tail`、`insert_after`
- 刪除：`delete_at_head`、`delete_at_tail`、`delete_first_match`、`delete_all_matches`、`efficient_delete_match`
- 遍歷與查詢：`print_list`、`list_length`、`length`、`recursive_length`、`count_matches`、`is_list_contains`
- 修改與整理：`replace_matches`、`reverse_list`、`append_list`、`sort_list`、`delete_duplicates`
- 記憶體釋放：`free_list`

**實作備註：**
* `insert_after` 在找不到目標值時，預設將新節點附加至串列尾端。
* 為維持既有呼叫介面相容性（Backward Compatibility），另保留 `delete_all_match`、`is_member` 與 `delete_list` 別名；新程式碼建議優先使用 `delete_all_matches`、`is_list_contains` 與 `free_list`。

## 建置函式庫

使用支援 C17 的 GCC 編譯物件檔：

```sh
gcc -std=c17 -Wall -Wextra -Werror -c linked_list.c
```

## 建置並執行測試

```sh
gcc -std=c17 -Wall -Wextra -Werror linked_list.c test_linked_list.c -o test_linked_list
./test_linked_list
```

Windows PowerShell 可執行：

```powershell
.\test_linked_list.exe
```

目前環境的 GCC 6.3 不接受 `-std=c17`；可改用 `-std=c11` 執行等效的嚴格編譯檢查，或使用支援 C17 的較新 GCC。

## 驗證截圖

將測試與建置截圖放在 `docs/`，README 會顯示如下：

![所有測試通過](docs/test_pass.png)

![建置零警告](docs/build_zero_warning.png)
