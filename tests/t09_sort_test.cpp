// Test T09: comesBefore(), sortMatches() and rankMatches().
// Build (from the repo root): g++ -std=c++17 -Wall -Wextra tests/t09_sort_test.cpp -o bin/t09_test
// Run   (from the repo root): bin/t09_test
//
// Reuses the real code in src/main.cpp; its main() is renamed so this file can have its own.

#define main p5_main
#include "../src/main.cpp"
#undef main

Match makeMatch(string id, int ratingTenths, int sim, int stock, int adj) {
    Match m;
    m.p.id = id;
    m.p.ratingTenths = ratingTenths;
    m.sim = sim;
    m.stock = stock;
    m.adj = adj;
    m.finalScore = sim + adj;
    m.reasons = "";
    return m;
}

bool check(bool condition, string what) {
    if (!condition) {
        cout << "FAIL: " << what << endl;
    }
    return condition;
}

int main() {
    bool ok = true;

    // 1. sortMatches: the 7 results of brief section 6, in a scrambled order.
    vector<Match> matches;
    matches.push_back(makeMatch("P004", 45, 3, 5, 1));
    matches.push_back(makeMatch("P007", 44, 4, 4, 1));
    matches.push_back(makeMatch("P003", 48, 10, 0, -5));
    matches.push_back(makeMatch("P006", 42, 4, 1, 0));
    matches.push_back(makeMatch("P002", 46, 7, 2, 0));
    matches.push_back(makeMatch("P008", 46, 4, 3, 1));
    matches.push_back(makeMatch("P005", 43, 7, 12, 1));
    sortMatches(matches);
    string expected[] = {"P005", "P002", "P003", "P008", "P007", "P006", "P004"};
    for (int i = 0; i < 7; i++) {
        ok = check(matches[i].p.id == expected[i], "sortMatches order at rank " + to_string(i + 1)) && ok;
    }

    // 2. comesBefore: last tie-break (same final, sim, rating) -> smaller product_id first.
    Match a = makeMatch("P010", 40, 5, 3, 1);
    Match b = makeMatch("P009", 40, 5, 3, 1);
    ok = check(comesBefore(b, a) && !comesBefore(a, b), "tie-break on product_id") && ok;

    // 3. Empty list and one item must not crash.
    vector<Match> empty;
    sortMatches(empty);
    vector<Match> one;
    one.push_back(a);
    sortMatches(one);

    // 4. rankMatches on data/sample, P001 at S001 (brief section 6).
    vector<Product> products;
    vector<StockItem> inventory;
    loadProducts("data/sample", products);
    loadInventory("data/sample", inventory);
    int qi = indexOfId(products, "P001");
    vector<Match> ranked;
    int excluded = rankMatches(products, inventory, products[qi], "S001", -1, "", ranked);
    int finals[] = {8, 7, 5, 5, 5, 4, 4};
    ok = check(ranked.size() == 7 && excluded == 0, "sample: 7 matches, none excluded") && ok;
    for (int i = 0; i < (int)ranked.size() && i < 7; i++) {
        ok = check(ranked[i].p.id == expected[i] && ranked[i].finalScore == finals[i],
                   "sample: rank " + to_string(i + 1)) && ok;
    }
    ok = check(ranked[0].reasons == "category +4, brand +3", "sample: reasons of P005") && ok;
    ok = check(ranked[1].reasons == "category +4, close price +2, close rating +1", "sample: reasons of P002") && ok;
    ok = check(ranked[2].reasons == "category +4, brand +3, close price +2, close rating +1", "sample: reasons of P003") && ok;

    // 5. rankMatches on data/full: max price 4,000,000 at S002 excludes 8 products (brief section 6).
    vector<Product> fullProducts;
    vector<StockItem> fullInventory;
    loadProducts("data/full", fullProducts);
    loadInventory("data/full", fullInventory);
    int fq = indexOfId(fullProducts, "P001");
    vector<Match> fullRanked;
    excluded = rankMatches(fullProducts, fullInventory, fullProducts[fq], "S002", 4000000, "", fullRanked);
    ok = check(excluded == 8, "full: 8 products above max price") && ok;
    ok = check(fullRanked[0].p.id == "P003" && fullRanked[0].finalScore == 11, "full S002: P003 first with 11") && ok;

    // 6. --brand Nike: only Nike products; TC02 boundary P040 has no price/rating reason.
    excluded = rankMatches(fullProducts, fullInventory, fullProducts[fq], "S001", -1, "Nike", fullRanked);
    bool allNike = true;
    for (int i = 0; i < (int)fullRanked.size(); i++) {
        if (fullRanked[i].p.brand != "Nike") {
            allNike = false;
        }
        if (fullRanked[i].p.id == "P040") {
            ok = check(fullRanked[i].reasons == "category +4, brand +3", "TC02: P040 reasons") && ok;
        }
    }
    ok = check(allNike, "brand filter keeps only Nike") && ok;

    if (ok) {
        cout << "PASS: T09 ranking matches brief section 6" << endl;
        return 0;
    }
    return 1;
}
