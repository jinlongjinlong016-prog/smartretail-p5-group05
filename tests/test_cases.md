# Test cases – P5 Similar Product Finder

Build: `g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p5`

TC01–TC07 follow the 7 types in section 4.1 of the submission guide. Every case of section 7 of the P5 brief also has a test; the table below shows where each one is. TC08–TC10 are the team's own extra tests for the brief cases that do not fit TC01–TC07.

| Brief section 7 | Test here |
|---|---|
| TC01 Runs correctly on sample | TC01 |
| TC02 P040 vs P001: price exactly 20%, rating exactly 0.3 | TC07 (project trap) |
| TC03 P039 has the same rating as P001 (tie-break) | TC08 |
| TC04 Bad lines in products.csv, edge/dirty | TC04 |
| TC05 Empty data | TC05 |
| TC06 Out of stock here but in another store; no stock line | TC09 |
| TC07 Max price: price exactly at the limit is kept; invalid max price or K | TC02 (boundary) and TC10 |

The Actual and Pass/Fail columns are filled from the last run before the final tag.

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
|---|---|---|---|---|---|
| TC01 | Normal: sample data, output matches section 6 of the brief | `bin/p5 data/sample P001` | Ranking by Final: P005 (Sim 7, stock 12, Final 8), P002 (7, 2, 7), P003 (10, 0, 5), P008 (4, 3, 5), P007 (4, 4, 5), P006 (4, 1, 4), P004 (3, 5, 4). Top-3: P005, P002, P003. P003 is marked out of stock with `in stock at: no other store`. Note: P003 is the most similar (10/10) but drops to rank 3 because it is out of stock. Reasons: P005 `category +4, brand +3`; P002 `category +4, close price +2, close rating +1`; P003 `category +4, brand +3, close price +2, close rating +1`. BEST SUBSTITUTE BY STORE: `S001 P005 Nike Revolution 7  8 pts  stock 12 <- current store` | | |
| TC02 | Boundary: stock 0 / 1 / 2 / 3, and a price exactly at the max price | `bin/p5 data/sample P001`; `bin/p5 data/full P001 S002 3 4000000` | sample at S001: P003 stock 0 → Adj −5 (still shown); P006 stock 1 → 0; P002 stock 2 → 0; P008 stock 3 → +1. full with max price 4,000,000: a product priced exactly 4,000,000 is kept (only prices above the limit are removed); the report ends with `Excluded (above max price 4,000,000): 8 products` | | |
| TC03 | Not found: product_id that does not exist | `bin/p5 data/full P999` | Clear message that P999 is not found; the program stops normally, no crash | | |
| TC04 | Invalid values: negative price, missing column, rating 5.6, duplicate id, bad stock | `bin/p5 data/full P001`; `bin/p5 data/edge/dirty P001` | full: warnings on cerr `products.csv line 42: invalid price`, `line 43: wrong column count`, `line 44: duplicate id P005, keep first`, `line 45: invalid rating`, `inventory.csv line 123: invalid stock`, `line 124: duplicate S001,P004, keep first`; 40 products and 121 stock rows loaded; the program continues. edge/dirty: `products.csv line 3: invalid price`, `line 4: invalid price`, `inventory.csv line 2: invalid stock`, `line 3: invalid stock`; 1 product and 1 stock row loaded; no crash | | |
| TC05 | Empty dataset | `bin/p5 data/edge/empty P001` | 0 products and 0 stock rows loaded; message that P001 is not found; no crash | | |
| TC06 | Divide by 0: query product with price 0 (the 20% rule would divide by the query price) | `bin/p5 tests/data/tc06_price0 P001` (copy of data/sample with the price of P001 set to 0) | No crash: the code uses cross-multiplication `priceDiff * 100 < 20 * q.price`, no division. With q.price = 0 the right side is 0, so no product gets `close price +2`; the other points are unchanged | | |
| TC07 | Project trap (brief TC02): P040 vs P001, price differs by exactly 20%, rating by exactly 0.3 | `bin/p5 data/full P001` | P040 gets neither the price point nor the rating point: Sim 7, reasons `category +4, brand +3` only (boundary is `<`, not `<=`) | | |
| TC08 | Tie-break (brief TC03): P039 has the same rating as P001 | `bin/p5 data/full P001` | Products with the same Final are ordered by Sim (high first), then rating (high first), then product_id (A to Z). P039 appears in exactly this order among the products with its Final and Sim | | |
| TC09 | Out of stock here but in another store; no stock line (brief TC06) | `bin/p5 data/full P001 S001 15`; then a copy of data/full with one line of inventory.csv for S001 deleted | P003 has stock 0 at S001, Adj −5, is still shown, and prints `in stock at: S002, S003`. In the copy, the product whose S001 line was deleted is treated as stock 0 (Adj −5, marked out of stock) | | |
| TC10 | Invalid parameters (brief TC07): max price `abc`, invalid K | `bin/p5 data/full P001 S001 3 abc`; `bin/p5 data/full P001 S001 0` | Clear error message for a max price / K that is not a positive integer; no crash, no report | | |
