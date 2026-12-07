// SmartRetail P5 - Goi y san pham thay the (Product substitution)
// Build: g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p5
// Moi task nam trong mot vung rieng co comment ghi ma task.

#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ============================================================
// T02 - Struct + doc rating            (Assignee: To Chau)
// ============================================================

struct Product {
    string id;
    string name;
    string category;
    string brand;
    long long price;    // VND, so nguyen
    int ratingTenths;   // rating x 10, vi du 4.7 -> 47
};

struct StockItem {
    string storeId;
    string productId;
    int stock;
};

// Doi chuoi rating thanh so nguyen "phan muoi": "4.7" -> 47, "5" -> 50.
// Chi nhan dang "d" hoac "d.d", gia tri toi da 5.0.
// Chuoi khong hop le -> tra ve -1.
int toTenths(string text) {
    int n = text.length();
    int result = -1;

    if (n == 1 && text[0] >= '0' && text[0] <= '9') {
        result = (text[0] - '0') * 10;
    } else if (n == 3 && text[0] >= '0' && text[0] <= '9' && text[1] == '.'
               && text[2] >= '0' && text[2] <= '9') {
        result = (text[0] - '0') * 10 + (text[2] - '0');
    }

    if (result > 50) {
        result = -1;        // rating lon hon 5.0 la sai
    }
    return result;
}

// ============================================================
// T03 - Doc products.csv                (Assignee: Jin Long)
// ============================================================

// Tach mot dong theo ky tu sep. Bo ky tu '\r' (tep tao tren Windows).
vector<string> splitLine(string line, char sep) {
    vector<string> fields;
    string cur = "";
    for (int i = 0; i < (int)line.length(); i++) {
        char ch = line[i];
        if (ch == sep) {
            fields.push_back(cur);
            cur = "";
        } else if (ch != '\r') {
            cur = cur + ch;
        }
    }
    fields.push_back(cur);
    return fields;
}

// true neu text co 1..15 ky tu va chi gom chu so 0-9 (gia am, rong, co chu -> false).
// Gioi han 15 chu so de stoll khong bi tran so.
bool isDigits(string text) {
    if (text == "" || text.length() > 15) {
        return false;
    }
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

// Tim tuan tu vi luc dang doc tep, mang chua duoc sap xep. Khong co -> -1.
int indexOfId(const vector<Product>& products, string id) {
    for (int i = 0; i < (int)products.size(); i++) {
        if (products[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Doc dataDir/products.csv vao products. Dong loi: in canh bao ra cerr kem so dong, bo qua.
// Tra ve false neu khong mo duoc tep; tep rong van tra ve true.
bool loadProducts(string dataDir, vector<Product>& products) {
    ifstream file(dataDir + "/products.csv");
    if (!file.is_open()) {
        cerr << "Error: cannot open " << dataDir << "/products.csv" << endl;
        return false;
    }

    string line;
    getline(file, line);            // bo dong tieu de
    int lineNo = 1;

    while (getline(file, line)) {
        lineNo = lineNo + 1;
        vector<string> fields = splitLine(line, ',');

        if (fields.size() != 6) {
            cerr << "Warning: products.csv line " << lineNo << ": wrong column count" << endl;
            continue;
        }
        if (fields[0] == "") {
            cerr << "Warning: products.csv line " << lineNo << ": empty id" << endl;
            continue;
        }
        if (!isDigits(fields[4])) {
            cerr << "Warning: products.csv line " << lineNo << ": invalid price" << endl;
            continue;
        }
        int r = toTenths(fields[5]);
        if (r < 0 || r > 50) {
            cerr << "Warning: products.csv line " << lineNo << ": invalid rating" << endl;
            continue;
        }
        if (indexOfId(products, fields[0]) != -1) {
            cerr << "Warning: products.csv line " << lineNo << ": duplicate id "
                 << fields[0] << ", keep first" << endl;
            continue;
        }

        Product p;
        p.id = fields[0];
        p.name = fields[1];
        p.category = fields[2];
        p.brand = fields[3];
        p.price = stoll(fields[4]);
        p.ratingTenths = r;
        products.push_back(p);
    }
    return true;
}

// ============================================================
// T04 - Read inventory.csv + stock lookup   (Assignee: Quang Linh)
// ============================================================

// Linear search for the (storeId, productId) pair. Not found -> -1.
int indexOfStock(const vector<StockItem>& items, string storeId, string productId) {
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i].storeId == storeId && items[i].productId == productId) {
            return i;
        }
    }
    return -1;
}

// Read dataDir/inventory.csv into items. Bad line: print a warning with the line number to cerr, skip it.
// Return false if the file cannot be opened; an empty file still returns true.
bool loadInventory(string dataDir, vector<StockItem>& items) {
    ifstream file(dataDir + "/inventory.csv");
    if (!file.is_open()) {
        cerr << "Error: cannot open " << dataDir << "/inventory.csv" << endl;
        return false;
    }

    string line;
    getline(file, line);            // skip the header line
    int lineNo = 1;

    while (getline(file, line)) {
        lineNo = lineNo + 1;
        vector<string> fields = splitLine(line, ',');

        if (fields.size() != 3) {
            cerr << "Warning: inventory.csv line " << lineNo << ": wrong column count" << endl;
            continue;
        }
        if (fields[0] == "" || fields[1] == "") {
            cerr << "Warning: inventory.csv line " << lineNo << ": empty store or product id" << endl;
            continue;
        }
        // At most 9 digits so stoi cannot overflow int.
        if (!isDigits(fields[2]) || fields[2].length() > 9) {
            cerr << "Warning: inventory.csv line " << lineNo << ": invalid stock" << endl;
            continue;
        }
        if (indexOfStock(items, fields[0], fields[1]) != -1) {
            cerr << "Warning: inventory.csv line " << lineNo << ": duplicate "
                 << fields[0] << "," << fields[1] << ", keep first" << endl;
            continue;
        }

        StockItem item;
        item.storeId = fields[0];
        item.productId = fields[1];
        item.stock = stoi(fields[2]);
        items.push_back(item);
    }
    return true;
}

// Stock of productId at storeId. No line for this pair -> 0 (brief section 2).
int stockOf(const vector<StockItem>& items, string storeId, string productId) {
    int i = indexOfStock(items, storeId, productId);
    if (i == -1) {
        return 0;
    }
    return items[i].stock;
}

// ============================================================
// T05 - Find a product (recursive)     (Assignee: Quang Linh)
// ============================================================

// Insertion sort: put products in ascending order of id ("P001" < "P002" < ...).
// Binary search in findProduct() only works on an array sorted this way.
void sortProductsById(vector<Product>& products) {
    for (int i = 1; i < (int)products.size(); i++) {
        Product key = products[i];
        int j = i - 1;
        while (j >= 0 && products[j].id > key.id) {
            products[j + 1] = products[j];      // shift the bigger id one place right
            j = j - 1;
        }
        products[j + 1] = key;
    }
}

// Recursive binary search for id in products[low..high] (products sorted by id).
// Returns the index of the product, or -1 if id is not in the range.
int findProduct(const vector<Product>& products, string id, int low, int high) {
    int result;
    if (low > high) {
        result = -1;                    // base case: empty range, id is not here
    } else {
        int mid = (low + high) / 2;
        if (products[mid].id == id) {
            result = mid;               // base case: found
        } else if (id < products[mid].id) {
            result = findProduct(products, id, low, mid - 1);     // search the left half
        } else {
            result = findProduct(products, id, mid + 1, high);    // search the right half
        }
    }
    return result;
}

// ============================================================
// T06 - Similarity score (core function)  (Assignee: To Chau)
// ============================================================

// Add one reason to the end of reasons, joined with ", ".
void addReason(string& reasons, string text) {
    if (reasons != "") {
        reasons = reasons + ", ";
    }
    reasons = reasons + text;
}

// Similarity score of product c compared with the query product q (0..10):
//   same category +4, same brand +3,
//   price difference < 20% of q's price +2 (cross-multiplied, no division),
//   rating difference < 0.3 +1 (ratings are stored in tenths, so compare with 3).
// Each criterion that scores adds its reason to reasons (for example "category +4, brand +3").
int similarity(const Product& q, const Product& c, string& reasons) {
    int score = 0;
    reasons = "";

    if (c.category == q.category) {
        score = score + 4;
        addReason(reasons, "category +4");
    }
    if (c.brand == q.brand) {
        score = score + 3;
        addReason(reasons, "brand +3");
    }

    long long priceDiff = llabs(c.price - q.price);
    if (priceDiff * 100 < 20 * q.price) {
        score = score + 2;
        addReason(reasons, "close price +2");
    }

    int ratingDiff = abs(c.ratingTenths - q.ratingTenths);
    if (ratingDiff < 3) {
        score = score + 1;
        addReason(reasons, "close rating +1");
    }

    return score;
}

// ============================================================
// T07 - Stock adjustment                  (Assignee: To Chau)
// ============================================================

// Score adjustment from the stock in the current store:
//   stock 0 -> -5 (out of stock, still shown), stock 1..2 -> 0, stock >= 3 -> +1.
int availabilityAdjustment(int stock) {
    int adj;
    if (stock == 0) {
        adj = -5;
    } else if (stock <= 2) {
        adj = 0;
    } else {
        adj = 1;
    }
    return adj;
}

// Other stores (not storeId) that still have productId (stock > 0),
// in inventory.csv order, joined with ", ". No other store -> "".
string availableElsewhere(const vector<StockItem>& items, string productId, string storeId) {
    string result = "";
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i].productId == productId && items[i].storeId != storeId
            && items[i].stock > 0) {
            if (result != "") {
                result = result + ", ";
            }
            result = result + items[i].storeId;
        }
    }
    return result;
}

// ============================================================
// T08 - Read command-line arguments    (Assignee: Quang Linh)
// ============================================================

// Everything the user typed on the command line, after checking.
struct Args {
    string dataDir;         // data_folder, e.g. data/sample
    string productId;       // query product, e.g. P001
    string storeId;         // default "S001"
    int k;                  // how many products in the Top-K, default 3
    long long maxPrice;     // -1 = no price limit
    string brand;           // "" = any brand (--brand not given)
    string exportFile;      // "" = no export (--export not given)
};

// Split argv into options and positional arguments.
// --brand <brand> and --export <file.csv> are saved into args; every other word goes into pos.
// An option without a value -> print an error to cerr and return false.
bool readOptions(int argc, char* argv[], Args& args, vector<string>& pos) {
    int i = 1;
    while (i < argc) {
        string word = argv[i];
        if (word == "--brand" || word == "--export") {
            if (i + 1 >= argc) {
                cerr << "Error: " << word << " needs a value" << endl;
                return false;
            }
            if (word == "--brand") {
                args.brand = argv[i + 1];
            } else {
                args.exportFile = argv[i + 1];
            }
            i = i + 2;                  // skip the option and its value
        } else {
            pos.push_back(word);
            i = i + 1;
        }
    }
    return true;
}

// Fill args from the command line:
//   p5 <data_folder> <product_id> [store_id] [K] [max_price] [--brand <brand>] [--export <file.csv>]
// Missing optional values keep their defaults. Bad value -> print the reason to cerr, return false.
bool parseArgs(int argc, char* argv[], Args& args) {
    args.storeId = "S001";
    args.k = 3;
    args.maxPrice = -1;
    args.brand = "";
    args.exportFile = "";

    vector<string> pos;
    bool ok = readOptions(argc, argv, args, pos);
    if (!ok) {
        return false;       // readOptions already printed the error
    }
    if (pos.size() < 2 || pos.size() > 5) {
        cerr << "Usage: p5 <data_folder> <product_id> [store_id] [K] [max_price]"
             << " [--brand <brand>] [--export <file.csv>]" << endl;
        return false;
    }
    args.dataDir = pos[0];
    args.productId = pos[1];
    if (pos.size() >= 3) {
        args.storeId = pos[2];
    }
    if (pos.size() >= 4) {
        // At most 9 digits so stoi cannot overflow int (same rule as T04).
        if (!isDigits(pos[3]) || pos[3].length() > 9) {
            cerr << "Error: K must be a positive integer: " << pos[3] << endl;
            return false;
        }
        args.k = stoi(pos[3]);
        if (args.k < 1) {
            cerr << "Error: K must be a positive integer: " << pos[3] << endl;
            return false;
        }
    }
    if (pos.size() == 5) {
        if (!isDigits(pos[4])) {        // negative, text or empty -> rejected
            cerr << "Error: max_price must be a positive integer: " << pos[4] << endl;
            return false;
        }
        args.maxPrice = stoll(pos[4]);
        if (args.maxPrice < 1) {        // 0 is not a positive price (brief section 4)
            cerr << "Error: max_price must be a positive integer: " << pos[4] << endl;
            return false;
        }
    }
    return true;
}

// ============================================================
// T09 - Xep hang                        (Assignee: Jin Long)
// ============================================================

// Ket qua cham diem cua mot san pham so voi san pham truy van.
struct Match {
    Product p;
    int sim;            // diem tuong tu 0-10 (T06)
    int stock;          // ton kho tai cua hang dang xet (khong co dong -> 0)
    int adj;            // dieu chinh ton kho -5 / 0 / +1 (T07)
    int finalScore;     // sim + adj
    string reasons;     // vi du "category +4, brand +3"
};

// true neu a phai dung truoc b:
// Final giam dan -> Sim giam dan -> rating giam dan -> product_id tang dan.
bool comesBefore(const Match& a, const Match& b) {
    if (a.finalScore != b.finalScore) {
        return a.finalScore > b.finalScore;
    }
    if (a.sim != b.sim) {
        return a.sim > b.sim;
    }
    if (a.p.ratingTenths != b.p.ratingTenths) {
        return a.p.ratingTenths > b.p.ratingTenths;
    }
    return a.p.id < b.p.id;
}

// Bubble sort tu viet (de bai cam std::sort). Sau moi luot, phan tu "cuoi bang" noi ve cuoi.
void sortMatches(vector<Match>& matches) {
    int n = matches.size();
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            if (comesBefore(matches[j + 1], matches[j])) {
                Match tmp = matches[j];
                matches[j] = matches[j + 1];
                matches[j + 1] = tmp;
            }
        }
    }
}

// Cham diem va xep hang moi san pham khac q tai cua hang storeId.
// maxPrice = -1: khong gioi han gia. brand = "": khong loc brand.
// Ket qua dua vao matches (da sap xep). Tra ve so san pham bi loai vi dat hon maxPrice.
int rankMatches(const vector<Product>& products, const vector<StockItem>& inventory,
                const Product& q, string storeId, long long maxPrice, string brand,
                vector<Match>& matches) {
    matches.clear();
    int excluded = 0;
    for (int i = 0; i < (int)products.size(); i++) {
        const Product& c = products[i];
        if (c.id == q.id) {
            continue;                                   // khong so voi chinh no
        }
        if (maxPrice != -1 && c.price > maxPrice) {
            excluded = excluded + 1;                    // gia dung bang maxPrice van giu
            continue;
        }
        if (brand != "" && c.brand != brand) {
            continue;
        }
        Match m;
        m.p = c;
        m.sim = similarity(q, c, m.reasons);            // T06: diem + ly do (in o Top-K, T10)
        m.stock = stockOf(inventory, storeId, c.id);    // T04: khong co dong -> 0
        m.adj = availabilityAdjustment(m.stock);        // T07
        m.finalScore = m.sim + m.adj;
        matches.push_back(m);
    }
    sortMatches(matches);
    return excluded;
}

// ============================================================
// T11 - Best substitute by store         (Assignee: Jin Long)
// ============================================================

// Danh sach cac cua hang trong inventory, moi cua hang mot lan,
// theo thu tu xuat hien dau tien trong inventory.csv.
vector<string> listStores(const vector<StockItem>& inventory) {
    vector<string> stores;
    for (int i = 0; i < (int)inventory.size(); i++) {
        bool seen = false;
        for (int j = 0; j < (int)stores.size(); j++) {
            if (stores[j] == inventory[i].storeId) {
                seen = true;
            }
        }
        if (!seen) {
            stores.push_back(inventory[i].storeId);
        }
    }
    return stores;
}

// In bang BEST SUBSTITUTE BY STORE: voi moi cua hang, xep hang lai bang rankMatches()
// theo ton kho cua chinh cua hang do (cung maxPrice va brand), in san pham dung dau.
// Danh dau cua hang dang xem (currentStore).
void bestSubstituteByStore(const vector<Product>& products, const vector<StockItem>& inventory,
                           const Product& q, string currentStore, long long maxPrice, string brand) {
    cout << "BEST SUBSTITUTE BY STORE" << endl;
    vector<string> stores = listStores(inventory);
    if (stores.size() == 0) {
        cout << "  (no store in inventory.csv)" << endl;
        return;
    }
    for (int s = 0; s < (int)stores.size(); s++) {
        vector<Match> matches;
        rankMatches(products, inventory, q, stores[s], maxPrice, brand, matches);
        cout << stores[s] << "   ";
        if (matches.size() == 0) {
            cout << "(no substitute)";
        } else {
            Match top = matches[0];
            cout << left << setw(32) << (top.p.id + " " + top.p.name)
                 << right << setw(2) << top.finalScore << " pts     stock " << top.stock;
        }
        if (stores[s] == currentStore) {
            cout << "   <- current store";
        }
        cout << endl;
    }
}

// ============================================================
// T10 - Print the report                  (Assignee: Quang Linh)
// ============================================================

// Price with a comma every 3 digits, e.g. 3590000 -> "3,590,000".
string formatPrice(long long price) {
    string digits = to_string(price);
    string result = "";
    int count = 0;
    for (int i = (int)digits.length() - 1; i >= 0; i--) {
        if (count == 3) {
            result = "," + result;
            count = 0;
        }
        result = digits[i] + result;
        count = count + 1;
    }
    return result;
}

// Stock text in the Top-K (same limits as T07): 0, 1..2, 3 or more.
string stockLabel(int stock) {
    string label;
    if (stock == 0) {
        label = "OUT OF STOCK - pre-order";
    } else if (stock <= 2) {
        label = "only " + to_string(stock) + " left";
    } else {
        label = to_string(stock) + " in stock";
    }
    return label;
}

// TOP K SIMILAR PRODUCTS: points, stock text, reasons and, when out of stock,
// the other stores that still have the product.
void printTopK(const vector<Match>& matches, int k, string storeId,
               const vector<StockItem>& inventory) {
    int shown = k;
    if ((int)matches.size() < k) {
        shown = matches.size();                 // fewer products than K: no reading past the end
    }
    cout << "TOP " << k << " SIMILAR PRODUCTS" << endl;
    for (int i = 0; i < shown; i++) {
        Match m = matches[i];
        string label = stockLabel(m.stock);
        cout << i + 1 << ". " << left << setw(28) << (m.p.id + " " + m.p.name)
             << right << setw(2) << m.finalScore << " pts  " << label << endl;
        cout << "   reasons: " << m.reasons << endl;
        if (m.stock == 0) {
            string others = availableElsewhere(inventory, m.p.id, storeId);   // T07
            if (others == "") {
                others = "no other store";
            }
            cout << "   in stock at: " << others << endl;
        }
    }
}

// The whole report (brief section 6): query line, full table, Top-K, out-of-stock note,
// BEST SUBSTITUTE BY STORE (T11) and, with a max price, the Excluded line at the end.
void printReport(const vector<Product>& products, const vector<StockItem>& inventory,
                 const Product& q, const vector<Match>& matches, int excluded,
                 string storeId, int k, long long maxPrice, string brand) {
    string priceText = formatPrice(q.price);
    cout << "QUERY: " << q.id << " " << q.name << "  (" << q.category << ", " << q.brand
         << ", " << priceText << ", " << q.ratingTenths / 10 << "."
         << q.ratingTenths % 10 << ")  @" << storeId << endl;
    cout << string(31, '-') << endl;
    cout << left << setw(28) << "" << right << setw(5) << "Sim" << setw(7) << "Stock"
         << setw(5) << "Adj" << setw(7) << "Final" << endl;
    int best = -1;                              // position of the most similar product
    for (int i = 0; i < (int)matches.size(); i++) {
        Match m = matches[i];
        string adjText = to_string(m.adj);
        if (m.adj > 0) {
            adjText = "+" + adjText;
        }
        cout << left << setw(28) << (m.p.id + " " + m.p.name) << right << setw(5) << m.sim
             << setw(7) << m.stock << setw(5) << adjText << setw(7) << m.finalScore;
        if (m.stock == 0) {
            cout << "    << OUT OF STOCK";
        }
        cout << endl;
        if (best == -1 || m.sim > matches[best].sim) {
            best = i;
        }
    }
    printTopK(matches, k, storeId, inventory);
    if (best > 0 && matches[best].stock == 0) {
        cout << "Note: " << matches[best].p.id << " is the most similar (" << matches[best].sim
             << "/10) but drops to rank " << best + 1 << " because it is out of stock." << endl;
    }
    bestSubstituteByStore(products, inventory, q, storeId, maxPrice, brand);   // T11
    if (maxPrice != -1) {
        string limitText = formatPrice(maxPrice);
        cout << "Excluded (above max price " << limitText << "): "
             << excluded << " products" << endl;
    }
}

// ============================================================
// T12 - Extension: --export               (Assignee: Jin Long)
// ============================================================

// Write the Top-K to a CSV file (brief section 7, extension):
//   header rank,store_id,product_id,sim,stock,final, then one line per product.
// Fewer products than K -> write only the ones there are.
// The file cannot be opened -> print an error to cerr and return false.
bool exportTopK(const vector<Match>& matches, int k, string storeId, string fileName) {
    ofstream file(fileName);
    if (!file.is_open()) {
        cerr << "Error: cannot open export file " << fileName << endl;
        return false;
    }
    int shown = k;
    if ((int)matches.size() < k) {
        shown = matches.size();                 // no reading past the end of matches
    }
    file << "rank,store_id,product_id,sim,stock,final" << endl;
    for (int i = 0; i < shown; i++) {
        Match m = matches[i];
        file << i + 1 << "," << storeId << "," << m.p.id << "," << m.sim << ","
             << m.stock << "," << m.finalScore << endl;
    }
    file.close();
    cout << "Exported top " << shown << " to " << fileName << endl;
    return true;
}

int main(int argc, char* argv[]) {
    Args args;                                                       // T08
    if (!parseArgs(argc, argv, args)) {                              // T08
        return 1;
    }

    vector<Product> products;
    if (!loadProducts(args.dataDir, products)) {
        return 1;
    }
    vector<StockItem> inventory;
    if (!loadInventory(args.dataDir, inventory)) {
        return 1;
    }

    sortProductsById(products);                                      // T05
    int qi = findProduct(products, args.productId, 0, (int)products.size() - 1);   // T05
    if (qi == -1) {
        cout << "Product " << args.productId << " not found" << endl;
        return 0;
    }

    vector<Match> matches;
    int excluded = rankMatches(products, inventory, products[qi], args.storeId,
                               args.maxPrice, args.brand, matches);                  // T09
    printReport(products, inventory, products[qi], matches, excluded,
                args.storeId, args.k, args.maxPrice, args.brand);                    // T10
    if (args.exportFile != "") {                                                     // T12
        if (!exportTopK(matches, args.k, args.storeId, args.exportFile)) {
            return 1;
        }
    }
    return 0;
}
