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
// T06 - Diem tuong tu (ham loi)          (Assignee: To Chau)
// ============================================================

// Diem tuong tu cua san pham c so voi san pham truy van q (0..10):
//   cung category +4, cung brand +3,
//   chenh gia < 20% gia cua q +2 (nhan cheo, khong chia),
//   chenh rating < 0.3 +1 (rating luu dang phan muoi nen so voi 3).
int similarity(Product q, Product c) {
    int score = 0;

    if (c.category == q.category) {
        score = score + 4;
    }
    if (c.brand == q.brand) {
        score = score + 3;
    }

    long long priceDiff = llabs(c.price - q.price);
    if (priceDiff * 100 < 20 * q.price) {
        score = score + 2;
    }

    int ratingDiff = abs(c.ratingTenths - q.ratingTenths);
    if (ratingDiff < 3) {
        score = score + 1;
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

// Noi them mot ly do vao reasons, cach nhau bang ", ".
void addReason(string& reasons, string text) {
    if (reasons != "") {
        reasons = reasons + ", ";
    }
    reasons = reasons + text;
}

// Ly do cham diem cua c so voi q, theo dung 4 tieu chi cua similarity() (T06):
// "category +4, brand +3, close price +2, close rating +1" (chi ghi tieu chi dat).
// Giu cung dieu kien voi similarity(): gia nhan cheo, rating so voi 3 phan muoi.
string buildReasons(const Product& q, const Product& c) {
    string reasons = "";
    if (c.category == q.category) {
        addReason(reasons, "category +4");
    }
    if (c.brand == q.brand) {
        addReason(reasons, "brand +3");
    }
    if (llabs(c.price - q.price) * 100 < 20 * q.price) {
        addReason(reasons, "close price +2");
    }
    if (abs(c.ratingTenths - q.ratingTenths) < 3) {
        addReason(reasons, "close rating +1");
    }
    return reasons;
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
        m.reasons = buildReasons(q, c);                 // ly do de in o Top-K (T10)
        m.sim = similarity(q, c);                       // T06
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

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: p5 <data_folder> <product_id> [store_id] [K] [max_price]"
             << " [--brand <brand>] [--export <file.csv>]" << endl;
        return 1;
    }

    vector<Product> products;
    if (!loadProducts(argv[1], products)) {
        return 1;
    }
    cout << "Loaded " << products.size() << " products" << endl;   // tam thoi, de kiem tra T03

    vector<StockItem> inventory;
    if (!loadInventory(argv[1], inventory)) {
        return 1;
    }
    cout << "Loaded " << inventory.size() << " stock rows" << endl;   // temporary, to check T04

    // Tam thoi (M2) de kiem tra T06: in diem Sim cua moi san pham
    // so voi san pham truy van. T09/T10 se thay bang bang xep hang.
    if (argc >= 3) {
        sortProductsById(products);                                      // T05
        int qi = findProduct(products, argv[2], 0, (int)products.size() - 1);   // T05
        if (qi == -1) {
            cout << "Product " << argv[2] << " not found" << endl;
            return 0;
        }
        cout << "Similarity to " << argv[2] << ":" << endl;
        for (int i = 0; i < (int)products.size(); i++) {
            if (i != qi) {
                cout << "  " << products[i].id << " sim="
                     << similarity(products[qi], products[i]) << endl;
            }
        }
    }
    // Temporary test for T07: stock, adjustment and other stores with stock.
    // T09/T10 will replace this with the ranking table.
    if (argc >= 3) {
        string storeId = "S001";
        if (argc >= 4) {
            storeId = argv[3];
        }
        cout << "Availability at " << storeId << ":" << endl;
        for (int i = 0; i < (int)products.size(); i++) {
            int stock = stockOf(inventory, storeId, products[i].id);
            string others = availableElsewhere(inventory, products[i].id, storeId);
            if (others == "") {
                others = "-";
            }
            cout << "  " << products[i].id << " stock=" << stock
                 << " adj=" << availabilityAdjustment(stock)
                 << " elsewhere=" << others << endl;
        }
    }
    return 0;
}