# T07 – Điều chỉnh tồn kho: `availabilityAdjustment()`, `availableElsewhere()`

Assignee: Tố Châu · Reviewer: Quang Linh

Dùng `struct StockItem` (T02) và dữ liệu `inventory` do `loadInventory()` (T04) đọc. Tồn kho tại cửa hàng đang xét lấy bằng `stockOf()` (T04).

---

## 1. `availabilityAdjustment(stock)`

Input: `stock` – tồn kho của sản phẩm tại cửa hàng đang xét (số nguyên ≥ 0; T04 đã bỏ dòng tồn kho âm).
Output: điểm điều chỉnh `adj`, được cộng vào điểm Sim: Final = Sim + Adj (T09).

| stock | adj | Ghi chú |
|---|---|---|
| 0 | −5 | hết hàng, vẫn hiển thị trong bảng |
| 1 hoặc 2 | 0 | |
| ≥ 3 | +1 | |

Biên: `stock <= 2` (có dấu `=`), nên stock = 2 được 0, stock = 3 được +1.

![Flowchart T07 availabilityAdjustment](T07-availabilityAdjustment.drawio.png)

Pseudocode:

```
FUNCTION availabilityAdjustment(stock)
    IF stock == 0 THEN
        adj = -5
    ELSE IF stock <= 2 THEN
        adj = 0
    ELSE
        adj = 1
    END IF
    RETURN adj
```

Kiểm tra biên:

| stock | stock == 0 ? | stock <= 2 ? | adj |
|---|---|---|---|
| 0 | Có | – | −5 |
| 1 | Không | Có | 0 |
| 2 | Không | Có | 0 |
| 3 | Không | Không | 1 |

---

## 2. `availableElsewhere(items, productId, storeId)`

Input: `items` – danh sách tồn kho (`vector<StockItem>`), `productId` – sản phẩm cần xem, `storeId` – cửa hàng đang xét.
Output: chuỗi mã các cửa hàng **khác** `storeId` còn hàng (stock > 0) của sản phẩm đó, theo thứ tự trong `inventory.csv`, ngăn cách bằng `", "`, ví dụ `"S002, S003"`. Không có cửa hàng nào → chuỗi rỗng `""`.

Dùng cho dòng "cửa hàng khác còn hàng" trong Top-K (T10).

Tìm tuần tự qua toàn bộ `items`, vì một sản phẩm có thể có ở nhiều cửa hàng.

![Flowchart T07 availableElsewhere](T07-availableElsewhere.drawio.png)

Pseudocode:

```
FUNCTION availableElsewhere(items, productId, storeId)
    result = ""
    FOR i = 0 TO số phần tử items - 1
        IF items[i].productId == productId
           AND items[i].storeId != storeId
           AND items[i].stock > 0 THEN
            IF result != "" THEN
                result = result + ", "          // đã có cửa hàng trước đó
            END IF
            result = result + items[i].storeId
        END IF
    END FOR
    RETURN result
```

Ví dụ, với inventory:

```
S001,P002,0
S002,P002,5
S003,P002,0
S003,P003,7
S002,P003,1
```

| Gọi | Kết quả | Vì sao |
|---|---|---|
| `availableElsewhere(items, "P002", "S001")` | `"S002"` | S003 có stock 0 nên không tính |
| `availableElsewhere(items, "P003", "S001")` | `"S003, S002"` | theo thứ tự dòng trong tệp |
| `availableElsewhere(items, "P002", "S002")` | `""` | S002 là cửa hàng đang xét; các cửa hàng còn lại hết hàng |

Các hình `.drawio.png` có nhúng sơ đồ: mở bằng draw.io (File → Open from → Device) để sửa.
