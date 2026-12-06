# T06 – Similarity score (core function): `similarity(q, c, reasons)`, `addReason()`

Assignee: Tố Châu · Reviewer: Quang Linh

Update (T06 fix): add the `reasons` parameter to record the reason for each criterion that scores, as asked in the brief: section 4 ("record the reason for each criterion that scored"), section 5 (sample function `similarity(q, c, reasons)`) and section 6 (`reasons:` line in the Top-K).

Input:
- `q` – the query product, `c` – the candidate product (`const Product&`: passed by reference so they are not copied, `const` because the function does not change them).
- `reasons` – the result text (`string&`: a reference, so the function can write the reasons back to the caller).

Output: the similarity score `score` (0..10); `reasons` holds the reasons joined with `", "`, for example `"category +4, brand +3"`. If no criterion scores, `reasons = ""`.

| Criterion | Points | Reason added | In the code |
|---|---|---|---|
| same category | +4 | `category +4` | `c.category == q.category` |
| same brand | +3 | `brand +3` | `c.brand == q.brand` |
| price difference **<** 20% of the query price | +2 | `close price +2` | `priceDiff * 100 < 20 * q.price` |
| rating difference **<** 0.3 | +1 | `close rating +1` | `ratingDiff < 3` (ratings stored in tenths) |

Notes:

- `llabs()` gives the absolute value of a `long long` (price), `abs()` of an `int` (rating); both are in `<cstdlib>`.
- The 20% rule uses **cross-multiplication**, no division: no rounding error and no divide by zero.
- The boundary uses `<`: a difference of **exactly** 20% in price or **exactly** 0.3 in rating gets **no** points (P040 compared with P001 in data/full).
- Reasons are joined by the helper `addReason()` (Subroutine symbol in the flowchart), so there is no extra comma when the first criterion does not score.

## 1. `similarity(q, c, reasons)`

![Flowchart T06 similarity](T06-similarity.drawio.png)

Pseudocode:

```
FUNCTION similarity(q, c, reasons)
    score = 0
    reasons = ""
    IF c.category == q.category THEN
        score = score + 4
        addReason(reasons, "category +4")
    END IF
    IF c.brand == q.brand THEN
        score = score + 3
        addReason(reasons, "brand +3")
    END IF
    priceDiff = | c.price - q.price |
    IF priceDiff * 100 < 20 * q.price THEN
        score = score + 2
        addReason(reasons, "close price +2")
    END IF
    ratingDiff = | c.ratingTenths - q.ratingTenths |
    IF ratingDiff < 3 THEN
        score = score + 1
        addReason(reasons, "close rating +1")
    END IF
    RETURN score
```

## 2. `addReason(reasons, text)`

Adds `text` to the end of `reasons`; if `reasons` already has a reason, puts `", "` between them.

![Flowchart T06 addReason](T06-addReason.drawio.png)

Pseudocode:

```
FUNCTION addReason(reasons, text)
    IF reasons != "" THEN
        reasons = reasons + ", "
    END IF
    reasons = reasons + text
```

## Check against the sample output (brief section 6, `p5 data/sample P001`)

| Product | Sim | reasons (brief section 6) |
|---|---|---|
| P005 | 7 | category +4, brand +3 |
| P002 | 7 | category +4, close price +2, close rating +1 |
| P003 | 10 | category +4, brand +3, close price +2, close rating +1 |

The `.drawio.png` images contain the diagram: open them in draw.io (File → Open from → Device) to edit.
