// Test for T12 - exportTopK() (--export). Run from the repo root:
//   g++ -std=c++17 -Wall -Wextra tests/t12_export_test.cpp -o bin/t12_test
//   bin/t12_test
// Reuses the real code in src/main.cpp (its main() is renamed so this file has its own).
#define main p5_main
#include "../src/main.cpp"
#undef main

// Read a whole text file into lines.
vector<string> readLines(string fileName) {
    vector<string> lines;
    ifstream file(fileName);
    string line;
    while (getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

int failures = 0;

void check(bool ok, string what) {
    if (!ok) {
        cout << "FAIL: " << what << endl;
        failures = failures + 1;
    }
}

int main() {
    vector<Product> products;
    vector<StockItem> inventory;
    loadProducts("data/sample", products);
    loadInventory("data/sample", inventory);
    sortProductsById(products);
    int qi = findProduct(products, "P001", 0, (int)products.size() - 1);
    vector<Match> matches;
    rankMatches(products, inventory, products[qi], "S001", -1, "", matches);

    // 1. Sample, K = 3: header + the brief's Top 3 (P005 8, P002 7, P003 5).
    check(exportTopK(matches, 3, "S001", "bin/t12_sample.csv"), "export to bin/ should work");
    vector<string> lines = readLines("bin/t12_sample.csv");
    check(lines.size() == 4, "header + 3 lines");
    if (lines.size() == 4) {
        check(lines[0] == "rank,store_id,product_id,sim,stock,final", "header");
        check(lines[1] == "1,S001,P005,7,12,8", "rank 1 = P005");
        check(lines[2] == "2,S001,P002,7,2,7", "rank 2 = P002");
        check(lines[3] == "3,S001,P003,10,0,5", "rank 3 = P003 (out of stock)");
    }

    // 2. K bigger than the number of products: only the 7 products, no crash.
    check(exportTopK(matches, 9, "S001", "bin/t12_k9.csv"), "K = 9 should work");
    check(readLines("bin/t12_k9.csv").size() == 8, "K = 9 -> header + 7 lines");

    // 3. No products left (empty list): header only.
    vector<Match> none;
    check(exportTopK(none, 3, "S001", "bin/t12_empty.csv"), "empty list should work");
    check(readLines("bin/t12_empty.csv").size() == 1, "empty list -> header only");

    // 4. A file that cannot be opened: returns false (and prints an error).
    check(!exportTopK(matches, 3, "S001", "no_such_folder/out.csv"), "bad path -> false");

    // 5. data/full, S002, max 4,000,000: P003 is first with 11 at S002.
    vector<Product> fullProducts;
    vector<StockItem> fullInventory;
    loadProducts("data/full", fullProducts);
    loadInventory("data/full", fullInventory);
    sortProductsById(fullProducts);
    int fq = findProduct(fullProducts, "P001", 0, (int)fullProducts.size() - 1);
    vector<Match> fullMatches;
    rankMatches(fullProducts, fullInventory, fullProducts[fq], "S002", 4000000, "", fullMatches);
    check(exportTopK(fullMatches, 3, "S002", "bin/t12_full.csv"), "full export should work");
    vector<string> fullLines = readLines("bin/t12_full.csv");
    check(fullLines.size() == 4 && fullLines[1] == "1,S002,P003,10,13,11", "full rank 1 = P003 11");

    if (failures == 0) {
        cout << "PASS: T12 export Top-K to CSV" << endl;
    }
    return failures;
}
