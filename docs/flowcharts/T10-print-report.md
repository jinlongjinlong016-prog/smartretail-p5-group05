# T10 – printReport(), printTopK(), stockLabel(), formatPrice()

Prints the whole report of brief section 6 from the ranked list that `rankMatches()` (T09) returns. T10 only prints: it does not score or sort again.

Assignee: Quang Linh · Reviewer: Jin Long

Depends on: T09 `struct Match` and `rankMatches()` (already sorted Final → Sim → rating → id), T07 `availableElsewhere()`, T11 `bestSubstituteByStore()`.

| Function | Input | Output |
|---|---|---|
| `formatPrice(price)` | price in VND (`long long`) | text with a comma every 3 digits: `3590000` → `"3,590,000"` |
| `stockLabel(stock)` | stock in the current store | `0` → `"OUT OF STOCK - pre-order"`, `1..2` → `"only 2 left"`, `3+` → `"12 in stock"` (same limits as T07) |
| `printTopK(matches, k, storeId, inventory)` | ranked matches, K, current store, stock lines | prints `TOP K SIMILAR PRODUCTS`, points, stock text, `reasons:` and, when out of stock, `in stock at:` |
| `printReport(products, inventory, q, matches, excluded, storeId, k, maxPrice, brand)` | everything above + the query product and the excluded count | prints the full report (below) |

Report order (brief section 6):
1. `QUERY:` line with category, brand, price, rating and `@store`.
2. Full table: Sim, Stock, Adj, Final for every product in ranked order; `<< OUT OF STOCK` when stock is 0.
3. `TOP K SIMILAR PRODUCTS` (`printTopK`).
4. `Note:` when the most similar product is out of stock and is not rank 1.
5. `BEST SUBSTITUTE BY STORE` (T11).
6. With a max price, the last line `Excluded (above max price 4,000,000): 8 products`.

## Flowchart – printReport

Boxes with double side lines call functions that have their own flowchart (`formatPrice`, `printTopK`, `bestSubstituteByStore` in T11).

![Flowchart T10 printReport](T10-print-report.drawio.png)

## Flowchart – printTopK

![Flowchart T10 printTopK](T10-print-top-k.drawio.png)

## Flowchart – stockLabel

![Flowchart T10 stockLabel](T10-stock-label.drawio.png)

## Flowchart – formatPrice

![Flowchart T10 formatPrice](T10-format-price.drawio.png)

All four images were exported from draw.io with "Include a copy of my diagram", so they open again in draw.io (File → Open from → Device).

## Pseudocode

```
FUNCTION formatPrice(price)
    digits = to_string(price); result = ""; count = 0
    FOR i = digits.length() - 1 DOWN TO 0          // right to left
        IF count == 3 THEN
            result = "," + result
            count = 0
        END IF
        result = digits[i] + result
        count = count + 1
    END FOR
    RETURN result
END FUNCTION

FUNCTION stockLabel(stock)
    IF stock == 0 THEN label = "OUT OF STOCK - pre-order"
    ELSE IF stock <= 2 THEN label = "only " + stock + " left"
    ELSE label = stock + " in stock"
    RETURN label
END FUNCTION

FUNCTION printTopK(matches, k, storeId, inventory)
    shown = k
    IF matches.size() < k THEN shown = matches.size()   // fewer products than K
    PRINT "TOP " + k + " SIMILAR PRODUCTS"
    FOR i = 0 TO shown - 1
        m = matches[i]
        label = stockLabel(m.stock)
        PRINT (i + 1) + ". " + m.p.id + " " + m.p.name, m.finalScore + " pts  " + label
        PRINT "   reasons: " + m.reasons
        IF m.stock == 0 THEN
            others = availableElsewhere(inventory, m.p.id, storeId)   // T07
            IF others == "" THEN others = "no other store"
            PRINT "   in stock at: " + others
        END IF
    END FOR
END FUNCTION

FUNCTION printReport(products, inventory, q, matches, excluded, storeId, k, maxPrice, brand)
    priceText = formatPrice(q.price)
    PRINT "QUERY: " + q.id + " " + q.name + "  (" + q.category + ", " + q.brand + ", "
          + priceText + ", " + rating + ")  @" + storeId
    PRINT 31 dashes and the header "Sim  Stock  Adj  Final"
    best = -1
    FOR i = 0 TO matches.size() - 1
        m = matches[i]
        adjText = to_string(m.adj)
        IF m.adj > 0 THEN adjText = "+" + adjText
        PRINT m.p.id + " " + m.p.name, m.sim, m.stock, adjText, m.finalScore
        IF m.stock == 0 THEN PRINT "    << OUT OF STOCK"
        PRINT end of line
        IF best == -1 OR m.sim > matches[best].sim THEN best = i   // most similar so far
    END FOR
    printTopK(matches, k, storeId, inventory)
    IF best > 0 AND matches[best].stock == 0 THEN
        PRINT "Note: " + id + " is the most similar (" + sim + "/10) but drops to rank "
              + (best + 1) + " because it is out of stock."
    END IF
    bestSubstituteByStore(products, inventory, q, storeId, maxPrice, brand)   // T11
    IF maxPrice != -1 THEN
        limitText = formatPrice(maxPrice)
        PRINT "Excluded (above max price " + limitText + "): " + excluded + " products"
    END IF
END FUNCTION
```

Why `best` uses `>` and not `>=`: `matches` is already ranked, so on a tie in Sim the product ranked higher is kept as "the most similar".

Why `shown = min(K, matches.size())`: with `--brand` or a low max price there can be fewer products than K; the loop must not read past the end of `matches`.

## Changes in main()

The temporary test blocks of T03, T04, T06 and T07 are removed (their lines are not in the sample output). `main()` now loads the data, finds the query product (T05), calls `rankMatches()` (T09) and `printReport()` (T10). Store comes from the command line (default S001); K = 3 and no price limit / brand filter until T08 (`parseArgs`) reads them.

## Check against brief section 6 (TC01)

`bin/p5 data/sample P001`:

```
QUERY: P001 Nike Pegasus 41  (Running Shoes, Nike, 3,590,000, 4.7)  @S001
-------------------------------
                              Sim  Stock  Adj  Final
P005 Nike Revolution 7          7     12   +1      8
P002 Adidas Ultraboost 5        7      2    0      7
P003 Nike Vomero 18            10      0   -5      5    << OUT OF STOCK
P008 Nike Air Max 270           4      3   +1      5
P007 Puma Velocity Nitro        4      4   +1      5
P006 Adidas Duramo SL           4      1    0      4
P004 New Balance 1080           3      5   +1      4
TOP 3 SIMILAR PRODUCTS
1. P005 Nike Revolution 7       8 pts  12 in stock
   reasons: category +4, brand +3
2. P002 Adidas Ultraboost 5     7 pts  only 2 left
   reasons: category +4, close price +2, close rating +1
3. P003 Nike Vomero 18          5 pts  OUT OF STOCK - pre-order
   reasons: category +4, brand +3, close price +2, close rating +1
   in stock at: no other store
Note: P003 is the most similar (10/10) but drops to rank 3 because it is out of stock.
BEST SUBSTITUTE BY STORE
S001   P005 Nike Revolution 7           8 pts     stock 12   <- current store
```

Every part of section 6 is present with the same numbers and order: QUERY line, 7 rows (P005 8, P002 7, P003 5 `<< OUT OF STOCK`, P008 5, P007 5, P006 4, P004 4), `TOP 3 SIMILAR PRODUCTS` with `12 in stock`, `only 2 left`, `OUT OF STOCK - pre-order`, the three `reasons:` lines, `in stock at: no other store`, the `Note:` line and `BEST SUBSTITUTE BY STORE`.

Other checks:

| Command | Result |
|---|---|
| `bin/p5 data/full P001` | P003 (Sim 10, stock 0 at S001) is rank 15 → `Note: P003 is the most similar (10/10) but drops to rank 15 …` |
| `bin/p5 data/full P001 S002` | P003 rank 1 with 11 pts, `13 in stock`; no Note |
| `bin/p5 data/edge/empty P001` | `Product P001 not found`, no crash |
| `bin/p5 data/edge/dirty P001` | header and `TOP 3` with no rows, `(no substitute)`, no crash (fewer products than K) |
| K = 9 on data/sample (via T08 later) | only 7 products are printed, no reading past the end |
| max price 4,000,000 at S002 on data/full (via T08 later) | last line `Excluded (above max price 4,000,000): 8 products` |
