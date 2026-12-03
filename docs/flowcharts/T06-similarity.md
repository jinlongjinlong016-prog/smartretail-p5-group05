# T06 – Điểm tương tự (hàm lõi): `similarity(q, c)`

Assignee: Tố Châu · Reviewer: Quang Linh

Input: `q` – sản phẩm truy vấn, `c` – sản phẩm ứng viên (cả hai kiểu `Product`).
Output: điểm tương tự `score` trong khoảng 0..10.

| Điều kiện | Điểm | Trong code |
|---|---|---|
| cùng category | +4 | `c.category == q.category` |
| cùng brand | +3 | `c.brand == q.brand` |
| chênh giá **<** 20% giá sản phẩm truy vấn | +2 | `priceDiff * 100 < 20 * q.price` |
| chênh rating **<** 0.3 | +1 | `ratingDiff < 3` (rating lưu dạng phần mười) |

Ghi chú:

- `llabs()` lấy trị tuyệt đối của số `long long` (giá), `abs()` lấy trị tuyệt đối của số `int` (rating). Cả hai nằm trong `<cstdlib>`.
- So 20% bằng **nhân chéo** thay vì chia: |Δgiá| < 20% × q.price ⇔ |Δgiá| × 100 < 20 × q.price. Không có phép chia nên không lo sai số làm tròn, cũng không lỗi chia cho 0 khi `q.price = 0`.
- Biên dùng `<`, không phải `<=`. Lệch **đúng** 20% giá hoặc **đúng** 0.3 rating thì **không** được cộng điểm.

![Flowchart T06 similarity](T06-similarity.drawio.png)

Hình có nhúng sơ đồ: mở bằng draw.io (File → Open from → Device → chọn tệp này) để sửa.

Pseudocode:

```
FUNCTION similarity(q, c)
    score = 0
    IF c.category == q.category THEN
        score = score + 4
    END IF
    IF c.brand == q.brand THEN
        score = score + 3
    END IF
    priceDiff = | c.price - q.price |
    IF priceDiff * 100 < 20 * q.price THEN
        score = score + 2
    END IF
    ratingDiff = | c.ratingTenths - q.ratingTenths |
    IF ratingDiff < 3 THEN
        score = score + 1
    END IF
    RETURN score
```

Kiểm tra tay, với q = (Shoes, Nike, 2 000 000, 4.7) → q.ratingTenths = 47, 20 × q.price = 40 000 000:

| c | category | brand | priceDiff × 100 | +2? | ratingDiff | +1? | Sim |
|---|---|---|---|---|---|---|---|
| Shoes, Nike, 2 300 000, 4.5 | +4 | +3 | 30 000 000 | có | 2 | có | **10** |
| Shoes, Adidas, 2 400 000, 4.8 | +4 | | 40 000 000 | không (bằng, không nhỏ hơn) | 1 | có | **5** |
| Shoes, Puma, 1 600 000, 4.9 | +4 | | 40 000 000 | không (lệch đúng 20%) | 2 | có | **5** |
| Shoes, Puma, 1 600 001, 5.0 | +4 | | 39 999 900 | có | 3 | không (lệch đúng 0.3) | **6** |
| Shirt, Nike, 400 000, 4.4 | | +3 | 160 000 000 | không | 3 | không | **3** |
