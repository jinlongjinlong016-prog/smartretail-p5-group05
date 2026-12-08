# T12 – Extension: exportTopK() (`--export <file.csv>`)

Brief section 7, extension (optional, up to +0.5 for the whole team): *`--export <file.csv>` writes the Top-K to CSV with header `rank,store_id,product_id,sim,stock,final`. If the file cannot be opened, report an error.*

Assignee: Jin Long · Reviewer: Quang Linh

Depends on: T08 (`args.exportFile`, `args.k`, `args.storeId`), T09 (`struct Match`, `rankMatches()` gives the sorted list).

## exportTopK(matches, k, storeId, fileName)

**Input:** the sorted `matches` from `rankMatches()`, `k` (how many to write), the current `storeId`, and `fileName` from `--export`.
**Output:** the CSV file; returns `true` if it was written, `false` if the file could not be opened.

![Flowchart exportTopK](T12-exportTopK.png)

```
FUNCTION exportTopK(matches, k, storeId, fileName)
    open file fileName for writing
    IF file cannot be opened THEN
        PRINT to cerr "Error: cannot open export file " + fileName
        RETURN false
    END IF
    shown = k
    IF matches.size() < k THEN shown = matches.size()        // fewer products than K
    WRITE "rank,store_id,product_id,sim,stock,final"
    FOR i = 0 TO shown - 1
        WRITE (i + 1), storeId, matches[i].p.id, matches[i].sim, matches[i].stock, matches[i].finalScore
    END FOR
    close file
    PRINT "Exported top " + shown + " to " + fileName
    RETURN true
END FUNCTION
```

In `main()`, after `printReport()` (T10):

```
IF args.exportFile != "" THEN
    IF NOT exportTopK(matches, args.k, args.storeId, args.exportFile) THEN RETURN 1
END IF
```

Without `--export` nothing changes, so the sample output of brief section 6 stays the same.

Editable file: [T12-exportTopK.drawio](T12-exportTopK.drawio).

## Results

`p5 data/sample P001 --export top3.csv`:

```
rank,store_id,product_id,sim,stock,final
1,S001,P005,7,12,8
2,S001,P002,7,2,7
3,S001,P003,10,0,5
```

Same Top 3, same order and numbers as brief section 6.

`p5 data/full P001 S002 3 4000000 --export top3.csv` → first line `1,S002,P003,10,13,11`.

| Case | Result |
|---|---|
| K = 9 on `data/sample` (only 7 products) | header + 7 lines, no crash |
| No product left after the filters | header only |
| `--export no_such_folder/out.csv` | `Error: cannot open export file no_such_folder/out.csv`, exit code 1 |
| `--export` without a file name | `Error: --export needs a value` (T08), exit code 1 |

## Test

```
$ g++ -std=c++17 -Wall -Wextra tests/t12_export_test.cpp -o bin/t12_test
$ bin/t12_test
PASS: T12 export Top-K to CSV
```
