# T05 – sortProductsById(products), findProduct(products, id, low, high)

`main()` must find the query product (for example `P001`) in the product list. T05 does this in two steps: `sortProductsById` puts the products in ascending order of `product_id` with insertion sort, then `findProduct` looks for the id with a **recursive binary search** (grading item B1: hand-written sort and search, and a recursive function).

**Input (sortProductsById):** `products` – the array filled by `loadProducts` (`vector<Product>&`).
**Output (sortProductsById):** nothing is returned; `products` itself is now sorted by `id` ("P001" < "P002" < ...).

**Input (findProduct):** `products` – sorted by `id` (`const vector<Product>&`), `id` – the product id to find (`string`), `low`, `high` – the index range to search (`int`). The first call is `findProduct(products, id, 0, (int)products.size() - 1)`.
**Output (findProduct):** the index of the product with that `id`, or `-1` if it is not in the range (TC03: unknown id; TC05: empty dataset).

Assignee: Quang Linh · Reviewer: Jin Long

Depends on T02: `struct Product`, and on T03: `loadProducts()` fills the array before it is sorted.

## Flowchart – sortProductsById

![Flowchart T05 sortProductsById](T05-sort-products-by-id.drawio.png)

## Flowchart – findProduct

The two boxes with double side lines are recursive calls: `findProduct` calls itself, and its flowchart is this same chart.

![Flowchart T05 findProduct](T05-find-product.drawio.png)

Both images were exported from draw.io with "Include a copy of my diagram", so they open again in draw.io (File → Open from → Device).

## Pseudocode

```
FUNCTION sortProductsById(products)              // insertion sort by id
    i = 1
    WHILE i < products.size()
        key = products[i]
        j = i - 1
        WHILE j >= 0 AND products[j].id > key.id
            products[j + 1] = products[j]        // shift the bigger id one place right
            j = j - 1
        END WHILE
        products[j + 1] = key
        i = i + 1
    END WHILE
END FUNCTION

FUNCTION findProduct(products, id, low, high)    // recursive binary search
    IF low > high THEN
        result = -1                              // base case: empty range, not found
    ELSE
        mid = (low + high) / 2
        IF products[mid].id == id THEN
            result = mid                         // base case: found
        ELSE IF id < products[mid].id THEN
            result = findProduct(products, id, low, mid - 1)     // left half
        ELSE
            result = findProduct(products, id, mid + 1, high)    // right half
        END IF
    END IF
    RETURN result
END FUNCTION
```

Why sort first: binary search only works on a sorted array. `loadProducts` keeps the file order, so `main()` calls `sortProductsById` once before `findProduct`.

Why comparing ids as strings works: every id has the same form (`P` + 3 digits), so string order is the same as number order ("P009" < "P010").

Why the recursion always stops: each call searches a range at least one element smaller (`mid - 1` or `mid + 1`), so the range finally becomes empty (`low > high`) or the id is found.

## Trace on data/sample (8 products, ids P001 … P008 after sorting)

| Call | low | high | mid | products[mid].id | Result |
|---|---|---|---|---|---|
| `findProduct(products, "P006", 0, 7)` | 0 | 7 | 3 | P004 | "P006" > "P004" → right half |
| `findProduct(products, "P006", 4, 7)` | 4 | 7 | 5 | P006 | found, return 5 |
| `findProduct(products, "P999", 0, 7)` | 0 | 7 | 3 | P004 | right half |
| `findProduct(products, "P999", 4, 7)` | 4 | 7 | 5 | P006 | right half |
| `findProduct(products, "P999", 6, 7)` | 6 | 7 | 6 | P007 | right half |
| `findProduct(products, "P999", 7, 7)` | 7 | 7 | 7 | P008 | right half |
| `findProduct(products, "P999", 8, 7)` | 8 | 7 | – | – | low > high, return -1 |

## Expected results (for TC01, TC03, TC05)

| Command | Result |
|---|---|
| `bin/p5 data/sample P001` | P001 is found; the program goes on to score the other 7 products |
| `bin/p5 data/sample P999` | `Product P999 not found`, no crash |
| `bin/p5 data/full P040` | P040 (the last id) is found |
| `bin/p5 data/edge/empty P001` | 0 products, so the first call has `high = -1` and returns -1 at once: `Product P001 not found`, no crash |

Checked by also calling `findProduct` for every product in `data/sample`, `data/full` and `data/edge/dirty`: each id is found at the right index, and ids that are not in the loaded list return -1: P000, P999, and P041 (a bad line in data/full that loadProducts skips).
