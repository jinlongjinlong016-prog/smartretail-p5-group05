// Test T11: listStores() and bestSubstituteByStore().
// Build (from the repo root): g++ -std=c++17 -Wall -Wextra tests/t11_best_substitute_test.cpp -o bin/t11_test
// Run   (from the repo root): bin/t11_test
//
// Reuses the real code in src/main.cpp; its main() is renamed so this file can have its own.
// bestSubstituteByStore() prints to cout, so the test catches that text in a stringstream.

#include <sstream>
#define main p5_main
#include "../src/main.cpp"
#undef main

bool check(bool condition, string what) {
    if (!condition) {
        cout << "FAIL: " << what << endl;
    }
    return condition;
}

// Runs bestSubstituteByStore() and returns what it printed.
string captureTable(const vector<Product>& products, const vector<StockItem>& inventory,
                    const Product& q, string currentStore, long long maxPrice, string brand) {
    stringstream buffer;
    streambuf* old = cout.rdbuf(buffer.rdbuf());     // send cout into buffer
    bestSubstituteByStore(products, inventory, q, currentStore, maxPrice, brand);
    cout.rdbuf(old);                                   // put cout back
    return buffer.str();
}

bool contains(string text, string part) {
    return text.find(part) != string::npos;
}

int main() {
    bool ok = true;

    // 1. data/sample, P001 at S001: one store, same line as brief section 6.
    vector<Product> products;
    vector<StockItem> inventory;
    loadProducts("data/sample", products);
    loadInventory("data/sample", inventory);
    vector<string> stores = listStores(inventory);
    ok = check(stores.size() == 1 && stores[0] == "S001", "sample: one store S001") && ok;
    int qi = indexOfId(products, "P001");
    string table = captureTable(products, inventory, products[qi], "S001", -1, "");
    ok = check(contains(table, "BEST SUBSTITUTE BY STORE"), "sample: title") && ok;
    ok = check(contains(table, "S001   P005 Nike Revolution 7"), "sample: S001 -> P005") && ok;
    ok = check(contains(table, " 8 pts     stock 12   <- current store"), "sample: 8 pts, stock 12, current store") && ok;

    // 2. data/full, P001 seen from S001: each store re-ranked with its own stock.
    vector<Product> fullProducts;
    vector<StockItem> fullInventory;
    loadProducts("data/full", fullProducts);
    loadInventory("data/full", fullInventory);
    stores = listStores(fullInventory);
    ok = check(stores.size() == 3 && stores[0] == "S001" && stores[1] == "S002" && stores[2] == "S003",
               "full: stores S001, S002, S003 in file order") && ok;
    int fq = indexOfId(fullProducts, "P001");
    table = captureTable(fullProducts, fullInventory, fullProducts[fq], "S001", -1, "");
    ok = check(contains(table, "S001   P009"), "full: S001 -> P009") && ok;
    ok = check(contains(table, "S002   P003 Nike Vomero 18"), "full: S002 -> P003") && ok;
    ok = check(contains(table, "11 pts     stock 13"), "full: S002 P003 11 pts, stock 13") && ok;
    ok = check(contains(table, "S003   P003 Nike Vomero 18"), "full: S003 -> P003") && ok;
    ok = check(contains(table, "stock 8   <- current store"), "full: S001 marked as current store") && ok;

    // 3. The current-store mark follows the store_id given (S002 this time).
    table = captureTable(fullProducts, fullInventory, fullProducts[fq], "S002", -1, "");
    ok = check(contains(table, "stock 13   <- current store") && !contains(table, "stock 8   <- current store"),
               "full: mark moves to S002") && ok;

    // 4. Filters are passed on: --brand Puma leaves few products; max price 1 leaves none.
    table = captureTable(fullProducts, fullInventory, fullProducts[fq], "S001", 1, "");
    ok = check(contains(table, "S001   (no substitute)   <- current store"), "max price 1: no substitute") && ok;

    // 5. Empty inventory must not crash.
    vector<StockItem> noStock;
    table = captureTable(products, noStock, products[qi], "S001", -1, "");
    ok = check(contains(table, "(no store in inventory.csv)"), "empty inventory: message") && ok;

    if (ok) {
        cout << "PASS: T11 best substitute by store" << endl;
        return 0;
    }
    return 1;
}
