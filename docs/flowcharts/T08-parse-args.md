# T08 – parseArgs(argc, argv, args), readOptions(argc, argv, args, pos)

Reads the command line into one `Args` struct so the rest of `main()` never touches `argv` again:

```
p5 <data_folder> <product_id> [store_id] [K] [max_price] [--brand <brand>] [--export <file.csv>]
```

Defaults when a value is not given: `store_id = S001`, `K = 3`, no price limit (`maxPrice = -1`), any brand (`brand = ""`), no export (`exportFile = ""`). A bad value prints a clear message to `cerr` and `main()` stops with exit code 1, so the program never runs with a wrong K or price (TC07 in tests/test_cases.md).

**Input (parseArgs):** `argc`, `argv` – the command line as given to `main()`; `args` – the struct to fill (`Args&`).
**Output (parseArgs):** `true` if every value is valid, `false` otherwise (the reason is already printed to `cerr`).

**Input (readOptions):** `argc`, `argv`; `args` (`Args&`) – receives `--brand` / `--export` values; `pos` (`vector<string>&`, initially empty) – receives every other word in order.
**Output (readOptions):** `true`, or `false` if `--brand` or `--export` is the last word and has no value.

Assignee: Quang Linh · Reviewer: Jin Long

Depends on T03: `isDigits()` (1 to 15 characters, digits only, so negative numbers and text are rejected).

```cpp
struct Args {
    string dataDir;         // data_folder, e.g. data/sample
    string productId;       // query product, e.g. P001
    string storeId;         // default "S001"
    int k;                  // how many products in the Top-K, default 3
    long long maxPrice;     // -1 = no price limit
    string brand;           // "" = any brand (--brand not given)
    string exportFile;      // "" = no export (--export not given)
};
```

## Flowchart – readOptions

![Flowchart T08 readOptions](T08-read-options.drawio.png)

## Flowchart – parseArgs

The box with double side lines calls `readOptions`, which has its own flowchart above.

![Flowchart T08 parseArgs](T08-parse-args.drawio.png)

Both images were exported from draw.io with "Include a copy of my diagram", so they open again in draw.io (File → Open from → Device).

## Pseudocode

```
FUNCTION readOptions(argc, argv, args, pos)
    i = 1
    WHILE i < argc
        word = argv[i]
        IF word == "--brand" OR word == "--export" THEN
            IF i + 1 >= argc THEN
                PRINT to cerr "Error: " + word + " needs a value"
                RETURN false
            END IF
            IF word == "--brand" THEN args.brand = argv[i + 1]
            ELSE args.exportFile = argv[i + 1]
            i = i + 2                                  // skip the option and its value
        ELSE
            pos.push_back(word)
            i = i + 1
        END IF
    END WHILE
    RETURN true
END FUNCTION

FUNCTION parseArgs(argc, argv, args)
    args.storeId = "S001"; args.k = 3; args.maxPrice = -1; args.brand = ""; args.exportFile = ""
    ok = readOptions(argc, argv, args, pos)
    IF NOT ok THEN RETURN false                        // readOptions already printed the error
    IF pos.size() < 2 OR pos.size() > 5 THEN
        PRINT to cerr the usage line
        RETURN false
    END IF
    args.dataDir = pos[0]; args.productId = pos[1]
    IF pos.size() >= 3 THEN args.storeId = pos[2]
    IF pos.size() >= 4 THEN
        IF NOT isDigits(pos[3]) OR pos[3].length() > 9 THEN
            PRINT to cerr "Error: K must be a positive integer: " + pos[3]
            RETURN false
        END IF
        args.k = stoi(pos[3])
        IF args.k < 1 THEN
            PRINT to cerr "Error: K must be a positive integer: " + pos[3]
            RETURN false
        END IF
    END IF
    IF pos.size() == 5 THEN
        IF NOT isDigits(pos[4]) THEN
            PRINT to cerr "Error: max_price must be a positive integer: " + pos[4]
            RETURN false
        END IF
        args.maxPrice = stoll(pos[4])
        IF args.maxPrice < 1 THEN                      // 0 is not a positive price
            PRINT to cerr "Error: max_price must be a positive integer: " + pos[4]
            RETURN false
        END IF
    END IF
    RETURN true
END FUNCTION
```

Why options are read first: `--brand Nike` can come right after `product_id` or after `max_price`. Taking the options out first leaves the positional words in a fixed order (`pos[0]` = data folder, `pos[1]` = product id, …).

Why K has at most 9 digits: `k` is an `int` (up to 2,147,483,647), so any 9-digit number fits and `stoi` cannot overflow (same rule as T04). `max_price` is a `long long`, and `isDigits` already allows at most 15 digits.

Why `-1` means "no price limit": a real max_price can never be negative, because `isDigits` rejects the minus sign.

Why max_price = 0 is rejected: brief section 4 asks for an error when K or the maximum price is not a positive integer. `isDigits` lets `0` through, so `args.maxPrice < 1` is checked after `stoll`, the same way `args.k < 1` is checked for K. Without it, `p5 data/full P001 S001 3 0` would exclude every product.

## Expected results (for TC07 in tests/test_cases.md)

| Command | Result |
|---|---|
| `bin/p5 data/sample P001` | defaults S001, K = 3, no price limit, any brand: the report is the same as brief section 6 (TC01) |
| `bin/p5 data/full P001 S002 3 4000000` | report `@S002`, P003 rank 1 with 11 pts, last line `Excluded (above max price 4,000,000): 8 products` |
| `bin/p5 data/full P001 --brand Nike` | `--brand` right after the product id: store S001, K = 3, only the 11 Nike products in the table |
| `bin/p5 data/full P001 S001 5 4000000 --export out.csv --brand Adidas` | `TOP 5`, only Adidas products, `Excluded (above max price 4,000,000): 8 products`; `exportFile = out.csv` is kept for T12 |
| `bin/p5 data/sample P001 S001 9` | `TOP 9`, but only the 7 other products are printed (no reading past the end) |
| `bin/p5 data/full P001 S001 3 abc` | `Error: max_price must be a positive integer: abc`, exit code 1 |
| `bin/p5 data/full P001 S001 3 -5` | `Error: max_price must be a positive integer: -5`, exit code 1 |
| `bin/p5 data/full P001 S001 3 0` | `Error: max_price must be a positive integer: 0`, exit code 1 |
| `bin/p5 data/full P001 S001 0` | `Error: K must be a positive integer: 0`, exit code 1 |
| `bin/p5 data/full P001 S001 -2` | `Error: K must be a positive integer: -2`, exit code 1 |
| `bin/p5 data/full P001 S001 9999999999` | `Error: K must be a positive integer: 9999999999` (10 digits), exit code 1 |
| `bin/p5 data/full P001 --brand` | `Error: --brand needs a value`, exit code 1 |
| `bin/p5 data/sample` or `bin/p5` | usage line, exit code 1 |
| `bin/p5 data/full P001 S001 3 4000000 extra` | usage line (6 positional words), exit code 1 |

## Changes in main()

- `main()` calls `parseArgs()` first. If it returns `false`, `main()` returns 1 (the old `argc < 3` usage check is now inside `parseArgs`).
- `argv[1]` and `argv[2]` are replaced by `args.dataDir` and `args.productId`.
- The temporary defaults block from T10 (`storeId` from `argv[3]`, `k = 3`, `maxPrice = -1`, `brand = ""`) is removed. `rankMatches()` (T09) and `printReport()` (T10) now get `args.storeId`, `args.k`, `args.maxPrice` and `args.brand`. Before this change, `bin/p5 data/full P001 --brand Nike` took `--brand` as the store id, and K, max_price and `--brand` were ignored.

T08 only reads and checks the values; the max_price filter and the `--brand` filter are done in `rankMatches()` (T09), the K limit in `printTopK()` (T10), and the export by T12 (`args.exportFile`).
