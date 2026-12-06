# T11 – listStores(), bestSubstituteByStore()

Brief section 4: *Print the BEST SUBSTITUTE BY STORE table: for each store in inventory.csv, re-rank using that store's own stock and print the top product with its final score and stock. Mark the current store.* Brief section 5 suggests `rankMatches(...)` *(called again for each store)*.

Assignee: Jin Long · Reviewer: Tố Châu

Depends on: T09 `struct Match`, `rankMatches()` (which uses T04 `stockOf()`, T06 `similarity()`, T07 `availabilityAdjustment()`).

## 1. listStores(inventory)

**Input:** `inventory` (`const vector<StockItem>&`). **Output:** `vector<string>` – each `store_id` once, in the order it first appears in `inventory.csv`.

![Flowchart listStores](T11-listStores.png)

```
FUNCTION listStores(inventory)
    stores = empty list
    FOR i = 0 TO inventory.size() - 1
        seen = false
        FOR j = 0 TO stores.size() - 1
            IF stores[j] == inventory[i].storeId THEN seen = true
        END FOR
        IF NOT seen THEN stores.push_back(inventory[i].storeId)
    END FOR
    RETURN stores
END FUNCTION
```

The list of stores is not fixed in the code (S001…S003): it comes from the file, so the program also works on another data set.

## 2. bestSubstituteByStore(products, inventory, q, currentStore, maxPrice, brand)

**Input:** all products, all stock lines, the queried product `q`, the store from the command line (`currentStore`), `maxPrice` (`-1` = no limit) and `brand` (`""` = no filter) – the same filters as the main ranking.
**Output:** prints the table to `cout`; returns nothing.

![Flowchart bestSubstituteByStore](T11-bestSubstituteByStore.png)

```
FUNCTION bestSubstituteByStore(products, inventory, q, currentStore, maxPrice, brand)
    PRINT "BEST SUBSTITUTE BY STORE"
    stores = listStores(inventory)
    IF stores.size() == 0 THEN
        PRINT "  (no store in inventory.csv)"
        RETURN
    END IF
    FOR s = 0 TO stores.size() - 1
        rankMatches(products, inventory, q, stores[s], maxPrice, brand, matches)
        PRINT stores[s] + "   "
        IF matches.size() == 0 THEN
            PRINT "(no substitute)"                      // every product filtered out
        ELSE
            top = matches[0]                             // the best one for this store
            PRINT top.p.id + " " + top.p.name (width 32, left), top.finalScore (width 2) + " pts     stock " + top.stock
        END IF
        IF stores[s] == currentStore THEN PRINT "   <- current store"
        PRINT end of line
    END FOR
END FUNCTION
```

`matches.size() == 0` is checked before reading `matches[0]`, so a store with nothing left after the price/brand filters does not crash the program.

Editable files: [T11-listStores.drawio](T11-listStores.drawio), [T11-bestSubstituteByStore.drawio](T11-bestSubstituteByStore.drawio).

## Check against the brief and data/full

`p5 data/sample P001` – same line as brief section 6:

```
BEST SUBSTITUTE BY STORE
S001   P005 Nike Revolution 7           8 pts     stock 12   <- current store
```

`p5 data/full P001` (current store S001) – each store has its own best substitute:

```
BEST SUBSTITUTE BY STORE
S001   P009 Asics Gel-Nimbus 26         8 pts     stock 8   <- current store
S002   P003 Nike Vomero 18             11 pts     stock 13
S003   P003 Nike Vomero 18             11 pts     stock 8
```

P003 (similarity 10) is out of stock at S001 (−5), so it is not the best there, but it is in stock at S002 and S003 (+1 → 11) and comes first in those stores.

## Test

```
$ g++ -std=c++17 -Wall -Wextra tests/t11_best_substitute_test.cpp -o bin/t11_test
$ bin/t11_test
PASS: T11 best substitute by store
```

Checks: `listStores` gives S001 for sample and S001, S002, S003 (file order) for full; the sample line matches the brief; full gives P009 / P003 / P003 with the right points and stock; the `<- current store` mark follows the store_id given; with max price 1 every store prints `(no substitute)`; an empty inventory prints a message instead of crashing.
