# T07 – Stock adjustment: `availabilityAdjustment()`, `availableElsewhere()`

Assignee: Tố Châu · Reviewer: Quang Linh

Uses `struct StockItem` (T02) and the `inventory` list read by `loadInventory()` (T04). The stock in the current store comes from `stockOf()` (T04).

---

## 1. `availabilityAdjustment(stock)`

Input: `stock` – stock of the product in the current store (integer ≥ 0; T04 already skips negative stock lines).
Output: the adjustment `adj`, added to the similarity score: Final = Sim + Adj (T09).

| stock | adj | Note |
|---|---|---|
| 0 | −5 | out of stock, still shown in the table |
| 1 or 2 | 0 | |
| 3 or more | +1 | |

Boundary: `stock <= 2` (with `=`), so stock 2 gives 0 and stock 3 gives +1.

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

Boundary check:

| stock | stock == 0 ? | stock <= 2 ? | adj |
|---|---|---|---|
| 0 | Yes | – | −5 |
| 1 | No | Yes | 0 |
| 2 | No | Yes | 0 |
| 3 | No | No | 1 |

---

## 2. `availableElsewhere(items, productId, storeId)`

Input: `items` – the stock list (`vector<StockItem>`), `productId` – the product to check, `storeId` – the current store.
Output: the IDs of the **other** stores (not `storeId`) that still have the product (stock > 0), in the order of `inventory.csv`, joined with `", "`, for example `"S002, S003"`. If no other store has it, the result is `""`.

Used for the "in stock at" line of an out-of-stock product in the Top-K (T10). The brief (section 4) asks for stores with stock ≥ 1, which is the same as `stock > 0` for integers.

Linear search over all `items`, because one product can have lines in many stores.

![Flowchart T07 availableElsewhere](T07-availableElsewhere.drawio.png)

Pseudocode:

```
FUNCTION availableElsewhere(items, productId, storeId)
    result = ""
    FOR i = 0 TO size of items - 1
        IF items[i].productId == productId
           AND items[i].storeId != storeId
           AND items[i].stock > 0 THEN
            IF result != "" THEN
                result = result + ", "          // there is already a store before
            END IF
            result = result + items[i].storeId
        END IF
    END FOR
    RETURN result
```

Example, with these inventory lines:

```
S001,P002,0
S002,P002,5
S003,P002,0
S003,P003,7
S002,P003,1
```

| Call | Result | Why |
|---|---|---|
| `availableElsewhere(items, "P002", "S001")` | `"S002"` | S003 has stock 0, so it is not counted |
| `availableElsewhere(items, "P003", "S001")` | `"S003, S002"` | in the order of the file |
| `availableElsewhere(items, "P002", "S002")` | `""` | S002 is the current store; the other stores are out of stock |

## Check against the brief

- `p5 data/sample P001` at S001: Stock and Adj are the same as the Stock and Adj columns of the sample output (brief section 6). P003 has no other store, as in `in stock at: no other store`.
- `p5 data/full P001 S001`: `P003 stock=0 adj=-5 elsewhere=S002, S003` (brief section 7: out of stock in this store but available in another store).

The `.drawio.png` images contain the diagram: open them in draw.io (File → Open from → Device) to edit.
