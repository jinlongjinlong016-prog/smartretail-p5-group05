# T04 – loadInventory(dataDir, items), stockOf(items, storeId, productId)

Reads `inventory.csv` into the `items` array, skipping bad lines and printing a warning with the line number to `cerr` (brief section 4 and TC04). `stockOf` returns how many units of a product a store has; a store/product pair with no line counts as stock 0 (brief section 2, TC06).

**Input (loadInventory):** `dataDir` – data folder (`string`), `items` – result array (`vector<StockItem>&`, initially empty).
**Output (loadInventory):** `true` if the file could be opened (even when it is empty), `false` if it could not. `items` holds the valid rows in file order.

**Input (stockOf):** `items` – the array filled by `loadInventory`, `storeId`, `productId` (`string`).
**Output (stockOf):** the stock of that product at that store (`int`), or `0` if there is no line for the pair.

Assignee: Quang Linh · Reviewer: Jin Long

Depends on T02: `struct StockItem { storeId, productId (string), stock (int) }`, and on the T03 helpers `splitLine()` and `isDigits()`.

## Flowchart – loadInventory

```mermaid
flowchart TD
    A(["Start loadInventory(dataDir, items)"]) --> B[/"Open dataDir + /inventory.csv"/]
    B --> C{"File opened?"}
    C -- No --> C1[/"cerr: Error: cannot open inventory.csv"/] --> R0(["Return false"])
    C -- Yes --> D[/"Read header line (skip it)"/]
    D --> E["lineNo = 1"]
    E --> F{"Read next line?"}
    F -- No --> R1(["Return true"])
    F -- Yes --> G["lineNo = lineNo + 1<br/>fields = splitLine(line, ',')"]
    G --> H{"fields.size() == 3?"}
    H -- No --> H1[/"cerr: wrong column count"/] --> F
    H -- Yes --> I{"store id and product id not empty?"}
    I -- No --> I1[/"cerr: empty store or product id"/] --> F
    I -- Yes --> J{"isDigits(stock) and at most 9 digits?"}
    J -- No --> J1[/"cerr: invalid stock"/] --> F
    J -- Yes --> K{"Pair already in items?<br/>indexOfStock() != -1"}
    K -- Yes --> K1[/"cerr: duplicate, keep first"/] --> F
    K -- No --> L["item.storeId, item.productId,<br/>item.stock = stoi(stock)<br/>items.push_back(item)"]
    L --> F
```

## Flowchart – stockOf

```mermaid
flowchart TD
    A(["Start stockOf(items, storeId, productId)"]) --> B[["i = indexOfStock(items, storeId, productId)"]]
    B --> C{"i == -1?"}
    C -- Yes --> D(["Return 0"])
    C -- No --> E(["Return items[i].stock"])
```

## Pseudocode

```
FUNCTION loadInventory(dataDir, items)
    OPEN file dataDir + "/inventory.csv"
    IF file is not open THEN
        PRINT to cerr "Error: cannot open inventory.csv"
        RETURN false
    END IF
    READ one line                              // skip header
    lineNo = 1
    WHILE READ line from file
        lineNo = lineNo + 1
        fields = splitLine(line, ',')
        IF fields.size() != 3 THEN
            PRINT to cerr "Warning: line " + lineNo + ": wrong column count"
            CONTINUE
        END IF
        IF fields[0] == "" OR fields[1] == "" THEN
            PRINT to cerr "Warning: line " + lineNo + ": empty store or product id"
            CONTINUE
        END IF
        IF NOT isDigits(fields[2]) OR fields[2].length() > 9 THEN   // negative, text, empty or too big
            PRINT to cerr "Warning: line " + lineNo + ": invalid stock"
            CONTINUE
        END IF
        IF indexOfStock(items, fields[0], fields[1]) != -1 THEN
            PRINT to cerr "Warning: line " + lineNo + ": duplicate, keep first"
            CONTINUE
        END IF
        item.storeId = fields[0]; item.productId = fields[1]; item.stock = stoi(fields[2])
        items.push_back(item)
    END WHILE
    RETURN true
END FUNCTION

FUNCTION indexOfStock(items, storeId, productId)    // linear search, -1 if not found
    FOR i = 0 TO items.size() - 1
        IF items[i].storeId == storeId AND items[i].productId == productId THEN RETURN i
    RETURN -1

FUNCTION stockOf(items, storeId, productId)
    i = indexOfStock(items, storeId, productId)
    IF i == -1 THEN RETURN 0                  // no line for this pair -> stock 0
    RETURN items[i].stock
```

Why at most 9 digits: `stock` is an `int`, which holds up to 2,147,483,647 (10 digits). Any 9-digit number fits, so `stoi` can never overflow.

Why linear search: the inventory is small (about 120 rows) and is never sorted by store and product, so binary search cannot be used.

## Expected results (for TC04, TC05, TC06)

| Command | Warnings on cerr (inventory.csv) | Valid stock rows |
|---|---|---|
| `bin/p5 data/sample P001` | none | 8 |
| `bin/p5 data/full P001` | line 123: invalid stock (S003,P010,−2); line 124: duplicate S001,P004, keep first | 121 |
| `bin/p5 data/edge/dirty P001` | line 2: invalid stock (−1); line 3: invalid stock (abc) | 1 |
| `bin/p5 data/edge/empty P001` | none | 0 |

| stockOf call | Result | Why |
|---|---|---|
| sample, S001, P001 | 8 | line exists |
| sample, S001, P003 | 0 | line exists, stock is 0 |
| sample, S009, P001 | 0 | no line for this pair |
| full, S001, P004 | 5 | first line kept, duplicate (9) skipped |
| edge/dirty, S001, P001 | 4 | the −1 line is skipped, the later valid line is kept |
