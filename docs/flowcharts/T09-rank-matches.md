# T09 – Ranking: comesBefore(), sortMatches(), rankMatches()

Scores every other product against the queried product for one store, applies the price/brand filters, and sorts the results (brief section 4: *final score descending → similarity descending → rating descending → product_id ascending*). `rankMatches` is called once for the current store, and again for each store by `bestSubstituteByStore` (T11), as the brief suggests.

Depends on: T02 (`Product`, `StockItem`), T04 `stockOf()`, T06 `similarity()`, T07 `availabilityAdjustment()`.

**Status:** all T09 functions are in `src/main.cpp`, after T07 and before `main()`. `rankMatches()` calls T07 `availabilityAdjustment()` (PR #10), so T09 is merged after PR #10.

## struct Match (new in T09 – used by T10, T11, T12)

| Field | Type | Meaning |
|---|---|---|
| `p` | `Product` | the candidate product |
| `sim` | `int` | similarity score 0–10 (T06) |
| `stock` | `int` | stock in the store being ranked, from `stockOf()` (no stock line → 0) |
| `adj` | `int` | stock adjustment −5 / 0 / +1 (T07) |
| `finalScore` | `int` | `sim + adj` |
| `reasons` | `string` | e.g. `category +4, brand +3`, filled by `similarity(q, c, m.reasons)` (T06) – printed under each Top-K item (T10) |

Signatures of the functions T09 calls (as merged on `main`):

```
int stockOf(const vector<StockItem>& items, string storeId, string productId)   // T04: stock, 0 if no line
int similarity(const Product& q, const Product& c, string& reasons)             // T06: 0..10, fills reasons (PR #14)
int availabilityAdjustment(int stock)                                           // T07: -5 / 0 / +1 (PR #10)
```

---

## 1. comesBefore(a, b)

**Input:** two `Match` values. **Output:** `true` if `a` must be listed before `b`.

![Flowchart comesBefore](T09-comesBefore.png)

```
FUNCTION comesBefore(a, b)
    IF a.finalScore != b.finalScore THEN RETURN a.finalScore > b.finalScore
    IF a.sim != b.sim THEN RETURN a.sim > b.sim
    IF a.p.ratingTenths != b.p.ratingTenths THEN RETURN a.p.ratingTenths > b.p.ratingTenths
    RETURN a.p.id < b.p.id
END FUNCTION
```

Each key is only checked when all earlier keys are equal. The last key (`product_id`) is unique, so two different products never tie.

## 2. sortMatches(matches)

**Input/Output:** `matches` (`vector<Match>&`), sorted in place. Own bubble sort – `std::sort` is not allowed.

![Flowchart sortMatches](T09-sortMatches.png)

```
FUNCTION sortMatches(matches)
    n = matches.size()
    FOR pass = 0 TO n - 2
        FOR j = 0 TO n - 2 - pass
            IF comesBefore(matches[j + 1], matches[j]) THEN
                swap matches[j] and matches[j + 1]
            END IF
        END FOR
    END FOR
END FUNCTION
```

After each pass the item that belongs last among the unsorted part has moved to the end, so the inner loop can stop one place earlier (`n - 1 - pass`).

## 3. rankMatches(products, inventory, q, storeId, maxPrice, brand, matches)

**Input:** all products, all stock lines, the queried product `q`, the store to rank for, `maxPrice` (`-1` = no limit), `brand` (`""` = no filter).
**Output:** `matches` filled and sorted; return value = number of products excluded because they cost more than `maxPrice`.

![Flowchart rankMatches](T09-rankMatches.png)

```
FUNCTION rankMatches(products, inventory, q, storeId, maxPrice, brand, matches)
    matches.clear()
    excluded = 0
    FOR i = 0 TO products.size() - 1
        c = products[i]
        IF c.id == q.id THEN CONTINUE                              // not against itself
        IF maxPrice != -1 AND c.price > maxPrice THEN              // price exactly maxPrice is kept
            excluded = excluded + 1
            CONTINUE
        END IF
        IF brand != "" AND c.brand != brand THEN CONTINUE
        m.p = c
        m.sim = similarity(q, c, m.reasons)                // T06: score, and fills m.reasons
        m.stock = stockOf(inventory, storeId, c.id)        // 0 when the store has no line
        m.adj = availabilityAdjustment(m.stock)
        m.finalScore = m.sim + m.adj
        matches.push_back(m)
    END FOR
    sortMatches(matches)
    RETURN excluded
END FUNCTION
```

Filters run **before** scoring (brief section 4). `price > maxPrice` (not `>=`) keeps a product whose price equals the limit (TC07).

Editable files: [T09-comesBefore.drawio](T09-comesBefore.drawio), [T09-sortMatches.drawio](T09-sortMatches.drawio), [T09-rankMatches.drawio](T09-rankMatches.drawio).

---

## Check against the sample output (`p5 data/sample P001`, S001)

| Rank | Product | Sim | Stock | Adj | Final | Why this position |
|---|---|---|---|---|---|---|
| 1 | P005 | 7 | 12 | +1 | 8 | highest final |
| 2 | P002 | 7 | 2 | 0 | 7 | |
| 3 | P003 | 10 | 0 | −5 | 5 | final ties with P008/P007 → highest sim |
| 4 | P008 | 4 | 3 | +1 | 5 | ties P007 on final and sim → rating 4.6 > 4.4 |
| 5 | P007 | 4 | 4 | +1 | 5 | |
| 6 | P006 | 4 | 1 | 0 | 4 | ties P004 on final → sim 4 > 3 |
| 7 | P004 | 3 | 5 | +1 | 4 | |

This matches the order and numbers in brief section 6 (checked with the real `similarity()`, `stockOf()` and T07 `availabilityAdjustment()` from `main` + PR #14). With `p5 data/full P001 S002 3 4000000`, `rankMatches` returns 8, matching the brief's `Excluded (above max price 4,000,000): 8 products`.

Reasons produced for the brief's Top-3: P005 `category +4, brand +3`; P002 `category +4, close price +2, close rating +1`; P003 `category +4, brand +3, close price +2, close rating +1` – same as brief section 6.

## Test

```
$ g++ -std=c++17 -Wall -Wextra tests/t09_sort_test.cpp -o bin/t09_test
$ bin/t09_test
PASS: T09 ranking matches brief section 6
```

The test (run from the repo root) checks: `sortMatches` puts the 7 sample results in the brief's order; `comesBefore` breaks a full tie on `product_id`; an empty list and one item do not crash; `rankMatches` on `data/sample` gives the brief's order, final scores and Top-3 reasons; on `data/full` (S002, max 4,000,000) it excludes 8 products and puts P003 first with 11; `--brand Nike` keeps only Nike, and TC02's P040 has only `category +4, brand +3`.
