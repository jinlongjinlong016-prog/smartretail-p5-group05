# Architecture – P5 Similar Product Finder

> Architecture document (T14). Function and struct names match `src/main.cpp` and the task assignment table in the README.
> Functions marked _(planned)_ have no code on `main` yet; this section will be updated when the matching task is merged.

## 1. Overall program flow

![Overall program flow](images/architecture-flowchart.png)

Editable draw.io file: [architecture-flowchart.drawio](images/architecture-flowchart.drawio).

Legend (brief section 2.6, Figure 1): rounded box = start/end, parallelogram = input/output, rectangle = process, rectangle with double side lines = call to a function that has its own flowchart in `docs/flowcharts/`, diamond = decision (Yes/No branches), black dot = branches join here. "max_price given and price > max_price?" is only true when a max_price is given; "--brand given and brand is different?" is only true when `--brand` is given.

Bad data lines (wrong column count, negative/empty price, invalid rating, duplicate id) do **not** stop the program: the loading function prints a warning with the line number to `cerr` and skips that line.

## 2. Core function

- `similarity(q, c)`: similarity score out of 10 (same category +4, same brand +3, price difference < 20% +2, rating difference < 0.3 +1). Flowchart and pseudocode: [T06-similarity.md](flowcharts/T06-similarity.md) (T06).

Worked example on `data/sample`, query product P001 (Running Shoes, Nike, 3,590,000, 4.7), store S001. P001 is the query, so it is not compared with itself. Price threshold = 20% × 3,590,000 = 718,000.

| Product | Category | Brand | Price diff (< 718,000?) | Rating diff in tenths (< 3?) | Sim | Stock | Adj | Final |
|---|---|---|---|---|---|---|---|---|
| P003 | +4 | +3 | 400,000 → +2 | 1 → +1 | 10 | 0 | −5 | 5 |
| P002 | +4 | 0 | 610,000 → +2 | 1 → +1 | 7 | 2 | 0 | 7 |
| P005 | +4 | +3 | 1,690,000 → 0 | 4 → 0 | 7 | 12 | +1 | 8 |
| P007 | +4 | 0 | 790,000 → 0 | 3 → 0 | 4 | 4 | +1 | 5 |
| P008 | 0 | +3 | 910,000 → 0 | 1 → +1 | 4 | 3 | +1 | 5 |
| P006 | +4 | 0 | 1,490,000 → 0 | 5 → 0 | 4 | 1 | 0 | 4 |
| P004 | 0 | 0 | 210,000 → +2 | 2 → +1 | 3 | 5 | +1 | 4 |

Order after ranking: P005 (8), P002 (7), P003 (5, Sim 10), P008 (5, rating 4.6), P007 (5, rating 4.4), P006 (4, Sim 4), P004 (4, Sim 3). Top-3 = P005, P002, P003. P003 is the most similar product but drops to rank 3 because it is out of stock.

## 3. Function and data map

### Call tree

```
main
├── parseArgs()                         T08 (planned)
├── loadProducts()                      T03
│   ├── splitLine()
│   ├── isDigits()
│   ├── toTenths()                      T02
│   └── indexOfId()
├── loadInventory()                     T04
├── sortProductsById()                  T05 (planned)
├── findProduct()  ── calls itself      T05 (planned, recursive)
├── similarity()                        T06 (planned)
├── stockOf()                           T04
├── availabilityAdjustment()            T07 (planned)
├── rankMatches()                       T09 (planned)
│   └── comesBefore()
├── printReport()                       T10 (planned)
│   └── availableElsewhere()            T07 (planned)
├── bestSubstituteByStore()             T11 (planned)
└── exportTopK()                        T12 (planned, only with --export)
```

### Structs

| struct | Field | Type | Meaning |
|---|---|---|---|
| `Product` | `id`, `name`, `category`, `brand` | `string` | one line of products.csv |
| | `price` | `long long` | price in VND, integer |
| | `ratingTenths` | `int` | rating × 10 (4.7 → 47) |
| `StockItem` | `storeId`, `productId` | `string` | one line of inventory.csv |
| | `stock` | `int` | units in stock, ≥ 0 |

_To be agreed by the team:_ ranking needs Sim, Stock, Adj, Final and the reason line for each candidate. Proposed: `struct Match { Product p; int sim; int stock; int adj; int finalScore; string reasons; }` (T09).

## 4. Input and output

- Read: `products.csv`, `inventory.csv` in `data_folder`.
- Write: `cout` (report), `cerr` (errors and bad-line warnings), CSV file for `--export` (Extension).

### What this project does NOT do
- No stock alert classification and no reorder calculation (P5 scope). P5 only reads stock to rank products.

## 5. Algorithms

| Task | Algorithm | Why |
|---|---|---|
| Check duplicate id while reading | Linear search (`indexOfId`) | The list is not sorted yet while reading, so binary search cannot be used |
| Sort products by `product_id` | Hand-written sort (`sortProductsById`) | Binary search only works on a sorted list |
| Find the query product | Recursive binary search (`findProduct`) | Each call removes half of the list: 45 products need at most 6 comparisons; the brief requires recursion |
| Rank candidates | Bubble sort with `comesBefore` | Small data (≤ 45 products); compares 4 keys: Final desc → Sim desc → rating desc → product_id asc |
| 20% price comparison | Cross multiplication `\|c.price − q.price\| * 100 < 20 * q.price` | No division, no floating-point error, no division by zero |
| Rating comparison | Integer tenths, `\|diff\| < 3` | With doubles, 4.7 − 4.4 = 0.30000000000000027, so `< 0.3` can be wrong |
