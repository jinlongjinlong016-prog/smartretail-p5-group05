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

The Actual and Pass/Fail columns come from the last run before the final tag: `main` at commit `6b35ce4`, built with `g++ -std=c++17 -Wall -Wextra` (no warnings), run on 2026-12-08. Actual shows the lines that matter for each test; the full output of every command was saved during the run.

**Result: 10 Pass, 0 Fail.**

Test data made for this table (copies of the lecturer's data, the original `data/` is not changed):
- `tests/data/tc06_price0/`: `data/sample` with the price of P001 set to 0.
- `tests/data/tc09_nostock/`: `data/full` without the inventory line `S001,P005`.

| ID | Scenario | Input (command) | Expected | Actual | Pass/Fail |
|---|---|---|---|---|---|
| TC01 | Normal: sample data, output matches section 6 of the brief | `bin/p5 data/sample P001` | Ranking by Final: P005 (Sim 7, stock 12, Final 8), P002 (7, 2, 7), P003 (10, 0, 5), P008 (4, 3, 5), P007 (4, 4, 5), P006 (4, 1, 4), P004 (3, 5, 4). Top-3: P005, P002, P003. P003 is marked out of stock with `in stock at: no other store`. Note: P003 is the most similar (10/10) but drops to rank 3 because it is out of stock. Reasons: P005 `category +4, brand +3`; P002 `category +4, close price +2, close rating +1`; P003 `category +4, brand +3, close price +2, close rating +1`. BEST SUBSTITUTE BY STORE: `S001 P005 Nike Revolution 7  8 pts  stock 12 <- current store` | `P005 7 12 +1 8`, `P002 7 2 0 7`, `P003 10 0 -5 5 << OUT OF STOCK`, `P008 4 3 +1 5`, `P007 4 4 +1 5`, `P006 4 1 0 4`, `P004 3 5 +1 4`. Top 3: P005, P002, P003 with the same reasons as section 6; P003 `in stock at: no other store`; `Note: P003 is the most similar (10/10) but drops to rank 3 because it is out of stock.`; `S001 P005 Nike Revolution 7 8 pts stock 12 <- current store`. exit 0 | Pass |
| TC02 | Boundary: stock 0 / 1 / 2 / 3, and a price exactly at the max price | `bin/p5 data/sample P001`; `bin/p5 data/full P001 S002 3 3990000` | sample at S001: P003 stock 0 → Adj −5 (still shown); P006 stock 1 → 0; P002 stock 2 → 0; P008 stock 3 → +1. full with max price 3,990,000: P003 (price exactly 3,990,000) is kept, at rank 1 with 11 pts; the report ends with `Excluded (above max price 3,990,000): 8 products` | sample: P003 stock 0 Adj -5, P006 stock 1 Adj 0, P002 stock 2 Adj 0, P008 stock 3 Adj +1. full S002 3990000: rank 1 `P003 Nike Vomero 18 11 pts 13 in stock` (price 3,990,000 kept); last line `Excluded (above max price 3,990,000): 8 products` | Pass |
| TC03 | Not found: product_id that does not exist | `bin/p5 data/full P999` | Clear message that P999 is not found; the program stops normally, no crash | 6 warnings, then `Product P999 not found`; exit 0, no crash | Pass |
| TC04 | Invalid values: negative price, missing column, rating 5.6, duplicate id, bad stock | `bin/p5 data/full P001`; `bin/p5 data/edge/dirty P001` | full: warnings on cerr `products.csv line 42: invalid price`, `line 43: wrong column count`, `line 44: duplicate id P005, keep first`, `line 45: invalid rating`, `inventory.csv line 123: invalid stock`, `line 124: duplicate S001,P004, keep first`; the bad lines are skipped and the full report is still printed. edge/dirty: `products.csv line 3: invalid price`, `line 4: invalid price`, `inventory.csv line 2: invalid stock`, `line 3: invalid stock`; empty table and `S001   (no substitute)` in BEST SUBSTITUTE BY STORE; no crash | full: the 6 warnings at products.csv lines 42, 43, 44, 45 and inventory.csv lines 123, 124, exactly as expected; the full report is printed after them. edge/dirty: `products.csv line 3: invalid price`, `line 4: invalid price`, `inventory.csv line 2: invalid stock`, `line 3: invalid stock`; empty table; `S001 (no substitute) <- current store`; exit 0 | Pass |
| TC05 | Empty dataset | `bin/p5 data/edge/empty P001` | `Product P001 not found`; no crash | `Product P001 not found`; exit 0, no crash | Pass |
| TC06 | Divide by 0: query product with price 0 (the 20% rule would divide by the query price) | `bin/p5 tests/data/tc06_price0 P001` (copy of data/sample, price of P001 set to 0) | No crash: the code uses cross-multiplication `priceDiff * 100 < 20 * q.price`, no division. With q.price = 0 no product gets `close price +2`: P002 drops from Sim 7 to 5, P003 from Sim 10 to 8; the other points are unchanged | `QUERY: P001 ... (Running Shoes, Nike, 0, 4.7)`; no crash; `P002 ... 5` (reasons `category +4, close rating +1`), `P003 ... 8 ... << OUT OF STOCK`; no product has `close price +2`; exit 0 | Pass |
| TC07 | Project trap (brief TC02): P040 vs P001, price differs by exactly 20%, rating by exactly 0.3 | `bin/p5 data/full P001` | P040 gets neither the price point nor the rating point: Sim 7, reasons `category +4, brand +3` only (boundary is `<`, not `<=`) | `5. P040 Nike Pegasus 41 GTX 8 pts 5 in stock`, `reasons: category +4, brand +3` (Sim 7, no price or rating point) | Pass |
| TC08 | Tie-break (brief TC03): P039 has the same rating as P001 | `bin/p5 data/full P001` | Same Final → Sim (high first) → rating (high first) → product_id (A to Z): P009 comes before P039 (both rating 4.7, so product_id decides), then P010, P013, P040, P005 | Final 8 / Sim 7 group in this order: P009, P039, P010, P013, P040, P005 | Pass |
| TC09 | Out of stock here but in another store; no stock line (brief TC06) | `bin/p5 data/full P001 S001 15`; `bin/p5 tests/data/tc09_nostock P001 S001 15` (copy of data/full without the inventory line `S001,P005`) | full: P003 has stock 0 at S001, Adj −5, is still shown, and prints `in stock at: S002, S003`. tc09_nostock: P005 has no stock line at S001, so it is treated as stock 0: Adj −5, marked out of stock. (`in stock at` is printed only for out-of-stock products inside the Top-K, brief section 4) | full S001 15: `15. P003 Nike Vomero 18 5 pts OUT OF STOCK - pre-order`, `in stock at: S002, S003`. tc09_nostock: `P005 Nike Revolution 7 7 0 -5 2 << OUT OF STOCK` (rank 28, outside the Top-15) | Pass |
| TC10 | Invalid parameters (brief TC07): max price `abc`, invalid K | `bin/p5 data/full P001 S001 3 abc`; `bin/p5 data/full P001 S001 0` | Clear error message for a max price / K that is not a positive integer; no crash, no report | `Error: max_price must be a positive integer: abc` (exit 1); `Error: K must be a positive integer: 0` (exit 1); no report | Pass |
