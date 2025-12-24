#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <ctime>
#include <algorithm>
#include <tuple>
#include <cstdlib>
#include <limits>

using namespace std;

struct Product {
    int id;
    string name;
    double price;
    string category;
    int stock;
};

struct CartItem {
    int id;
    string name;
    double price;
    int quantity;
};

// Centralized file paths
const string BASE_DIR = R"(C:\Users\USER\Documents\Arnel Paper Doc\c++_code\james\)";
const string PRODUCTS_FILE = BASE_DIR + "products.txt";
const string TRANSACTIONS_FILE = BASE_DIR + "transactions.txt";
const string RECEIPTS_DIR = BASE_DIR + "receipts\\";

void create_directory_if_needed() {
    // Create receipts directory if it doesn't exist
    string cmd = "mkdir \"" + RECEIPTS_DIR + "\" >nul 2>&1";
    system(cmd.c_str());

    // Also ensure base directory exists
    cmd = "mkdir \"" + BASE_DIR + "\" >nul 2>&1";
    system(cmd.c_str());
}


vector<Product> load_products_from_file(const string& filter_text = "", const string& category = "All") {
    ifstream file(PRODUCTS_FILE);
    if (!file.is_open()) return {};
    vector<Product> prods;
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token;

        if (!getline(ss, token, ',')) continue;
        int pid;
        try { pid = stoi(token); } catch (...) { continue; }

        if (!getline(ss, token, ',')) continue;
        string pname = token;

        if (!getline(ss, token, ',')) continue;
        double pprice;
        try { pprice = stod(token); } catch (...) { continue; }

        if (!getline(ss, token, ',')) continue;
        string pcat = token;

        if (!getline(ss, token, ',')) continue;
        int pstock;
        try { pstock = stoi(token); } catch (...) { continue; }

        bool cat_match = (category == "All" || pcat == category);
        bool text_match = filter_text.empty() || pname.find(filter_text) != string::npos;

        if (cat_match && text_match) {
            prods.push_back({pid, pname, pprice, pcat, pstock});
        }
    }
    file.close();
    return prods;
}

void init_files() {
    create_directory_if_needed();

    // Initialize products file
    ifstream check(PRODUCTS_FILE);
    bool exists = check.good();
    check.close();

    vector<Product> current_prods = load_products_from_file();
    if (!exists || current_prods.empty()) {
        ofstream out(PRODUCTS_FILE);
        vector<tuple<string, double, string, int>> samples = {
            {"Laptop Gaming", 1261.0, "Laptop", 15},
            {"Drone Mavic Pro", 1036.0, "Drone", 8},
            {"Canon Camera", 872.0, "Camera", 12},
            {"Iphone X - Black", 125.0, "Phone", 25},
            {"Logitech Keyboard", 152.0, "Accessories", 30},
            {"Acer Monitor", 90.0, "Monitor", 10},
            {"Ipad Gen-6", 923.0, "Tablet", 7},
            {"Razer Mamba Mouse", 57.0, "Mouse", 20},
            {"Logitech G Pro Wireless", 89.0, "Mouse", 18},
            {"ROG Strix GL504GV", 1362.0, "Laptop", 5},
            {"Samsung Monitor", 92.0, "Monitor", 9},
            {"ROG Phone", 129.0, "Phone", 15},
            {"Samsung Galaxy S21", 799.0, "Phone", 20},
            {"MacBook Air M2", 999.0, "Laptop", 12},
            {"iPad Pro 12.9", 1099.0, "Tablet", 6},
            {"Nikon DSLR", 650.0, "Camera", 8},
            {"Logitech MX Master Mouse", 99.0, "Mouse", 25},
            {"Dell UltraSharp Monitor", 450.0, "Monitor", 4},
            {"Wireless Earbuds Pro", 199.0, "Accessories", 35},
            {"DJI Mini Drone", 499.0, "Drone", 10},
            {"Sony A7 Camera", 1898.0, "Camera", 3},
            {"Samsung Galaxy Tab S8", 699.0, "Tablet", 9},
            {"HP Pavilion Laptop", 599.0, "Laptop", 18},
            {"Apple Magic Keyboard", 99.0, "Accessories", 22},
            {"Google Pixel 7", 599.0, "Phone", 28}
        };

        int cid = 1;
        cout << fixed << setprecision(2);
        for (const auto& s : samples) {
            out << cid++ << "," << get<0>(s) << "," << get<1>(s) << "," << get<2>(s) << "," << get<3>(s) << endl;
        }
        out.close();
    }

    // Initialize transactions file
    ifstream tcheck(TRANSACTIONS_FILE);
    if (!tcheck.good()) {
        ofstream outt(TRANSACTIONS_FILE);
        outt.close();
    }
    tcheck.close();
}

int get_next_trans_id() {
    ifstream file(TRANSACTIONS_FILE);
    if (!file.is_open()) return 1;

    string line;
    int max_id = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token;
        if (getline(ss, token, ',')) {
            try {
                int tid = stoi(token);
                if (tid > max_id) max_id = tid;
            } catch (...) {}
        }
    }
    file.close();
    return max_id + 1;
}

void update_stock_file(int product_id, int change) {
    vector<Product> prods = load_products_from_file();
    for (auto& p : prods) {
        if (p.id == product_id) {
            p.stock += change;
            if (p.stock < 0) p.stock = 0;
            break;
        }
    }

    ofstream file(PRODUCTS_FILE);
    cout << fixed << setprecision(2);
    for (const auto& p : prods) {
        file << p.id << "," << p.name << "," << p.price << "," << p.category << "," << p.stock << endl;
    }
    file.close();
}

void save_transaction_to_file(double subtotal, double discount, double fees, double total,
                              double cash, double change_amount, const vector<CartItem>& items,
                              const string& timestamp) {
    // Build items string
    string items_str;
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) items_str += ";";
        items_str += to_string(items[i].id) + ":" +
                    to_string(items[i].quantity) + ":" +
                    to_string(items[i].price) + ":" +
                    items[i].name;
    }

    int tid = get_next_trans_id();
    ofstream file(TRANSACTIONS_FILE, ios::app);
    if (!file.is_open()) {
        cout << "Error: Could not open transactions file for writing!" << endl;
        return;
    }

    cout << fixed << setprecision(2);
    file << tid << ","
         << subtotal << ","
         << discount << ","
         << fees << ","
         << total << ","
         << cash << ","
         << change_amount << ","
         << "\"" << items_str << "\","
         << timestamp << endl;

    file.close();
    cout << "Transaction #" << tid << " saved to: " << TRANSACTIONS_FILE << endl;
}

string generate_receipt(double subtotal, double discount, double fees, double total,
                        double cash, double change_amount, const vector<CartItem>& items,
                        const string& timestamp, int transaction_id) {

    // Create timestamp for filename
    time_t now_t = time(nullptr);
    tm* ltm = localtime(&now_t);
    char file_buf[20];
    strftime(file_buf, sizeof(file_buf), "%Y%m%d_%H%M%S", ltm);
    string file_ts(file_buf);

    // Create receipt filename
    string filename = RECEIPTS_DIR + "receipt_T" + to_string(transaction_id) + "_" + file_ts + ".txt";

    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error creating receipt file: " << filename << endl;
        return "";
    }

    // Write receipt content
    file << fixed << setprecision(2);
    file << string(50, '=') << endl;
    file << "           POINT OF SALE RECEIPT" << endl;
    file << string(50, '=') << endl;
    file << "Transaction ID: " << transaction_id << endl;
    file << "Date: " << timestamp << endl;
    file << string(50, '-') << endl;
    file << "ITEMS PURCHASED:" << endl;
    file << string(50, '-') << endl;

    // Write items
    for (const auto& item : items) {
        double item_total = item.price * item.quantity;
        string disp_name = item.name.substr(0, 29);
        file << left << setw(25) << disp_name
             << " x" << right << setw(3) << item.quantity
             << " @ $" << right << setw(8) << item.price
             << " = $" << right << setw(8) << item_total << endl;
    }

    file << string(50, '-') << endl;
    file << "Subtotal:                    $" << right << setw(8) << subtotal << endl;

    if (discount > 0) {
        file << "Senior/PWD Discount (20%):   $" << right << setw(8) << discount << endl;
        file << "After Discount:              $" << right << setw(8) << (subtotal - discount) << endl;
    }

    file << "Service Fee:                 $" << right << setw(8) << fees << endl;
    file << string(50, '-') << endl;
    file << "TOTAL AMOUNT DUE:            $" << right << setw(8) << total << endl;
    file << "CASH RECEIVED:               $" << right << setw(8) << cash << endl;
    file << "CHANGE GIVEN:                $" << right << setw(8) << change_amount << endl;
    file << string(50, '=') << endl;
    file << "      THANK YOU FOR YOUR PURCHASE!" << endl;
    file << string(50, '=') << endl;

    file.close();
    return filename;
}

void display_receipt(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open receipt file: " << filename << endl;
        return;
    }

    cout << "\n=== RECEIPT CONTENTS ===\n" << endl;
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

double calculate_subtotal(const vector<CartItem>& cart) {
    double sum = 0.0;
    for (const auto& item : cart) {
        sum += item.price * item.quantity;
    }
    return sum;
}

void clear_cart(vector<CartItem>& cart) {
    for (const auto& item : cart) {
        update_stock_file(item.id, item.quantity);
    }
    cart.clear();
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void display_products(const vector<Product>& prods) {
    system("cls");
    cout << fixed << setprecision(2);
    cout << string(80, '-') << endl;
    cout << left << setw(5) << "ID"
         << "| "
         << left << setw(30) << "Name"
         << "| "
         << right << setw(10) << "Price"
         << "| "
         << right << setw(10) << "Stock"
         << "| "
         << left << setw(15) << "Category"
         << "|" << endl;
    cout << string(80, '-') << endl;

    for (const auto& p : prods) {
        string disp_name = p.name.substr(0, 29);
        cout << left << setw(5) << p.id
             << "| "
             << left << setw(30) << disp_name
             << "| "
             << right << setw(10) << p.price
             << "| "
             << right << setw(10) << p.stock
             << "| "
             << left << setw(15) << p.category
             << "|" << endl;
    }
    cout << string(80, '-') << endl;
}

void handle_view_products(string& filter, string& cat, vector<CartItem>& cart) {
    bool in_view = true;
    while (in_view) {
        system("cls");
        cout << "Current filter: '" << filter << "' Category: '" << cat << "'" << endl;
        cout << "1. Change category" << endl;
        cout << "2. Set search filter" << endl;
        cout << "3. Clear filter" << endl;
        cout << "4. View products" << endl;
        cout << "5. Back to POS" << endl;
        cout << "Enter choice: ";
        int subch;
        cin >> subch;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (subch == 5) {
            in_view = false;
            continue;
        }

        if (subch == 1) {
            cout << "Enter category (All, Phone, Laptop, Tablet, Camera, Mouse, Monitor, Accessories, Drone): ";
            string newcat;
            getline(cin, newcat);
            if (!newcat.empty()) {
                cat = newcat;
            }
        } else if (subch == 2) {
            cout << "Enter search term: ";
            getline(cin, filter);
        } else if (subch == 3) {
            filter = "";
            cout << "Filter cleared." << endl;
        }

        // Always load and display after action
        auto prods = load_products_from_file(filter, cat);
        if (prods.empty()) {
            cout << "No products found matching the criteria." << endl;
            pause();
            continue;
        }

        display_products(prods);
        cout << "\n1. Add product to cart" << endl;
        cout << "2. Back to menu" << endl;
        cout << "Enter choice: ";
        int add_opt;
        cin >> add_opt;

        if (add_opt == 2) continue;
        if (add_opt != 1) continue;

        cout << "Enter product ID: ";
        int pid;
        cin >> pid;
        auto pit = find_if(prods.begin(), prods.end(), [pid](const Product& p) { return p.id == pid; });
        if (pit == prods.end()) {
            cout << "Product not found." << endl;
            pause();
            continue;
        }

        cout << "Enter quantity: ";
        int qty;
        cin >> qty;
        if (qty <= 0 || pit->stock < qty) {
            cout << "Invalid quantity or insufficient stock." << endl;
            pause();
            continue;
        }

        CartItem ci{pit->id, pit->name, pit->price, qty};
        auto cit = find_if(cart.begin(), cart.end(), [pid](const CartItem& c) { return c.id == pid; });
        if (cit != cart.end()) {
            cit->quantity += qty;
        } else {
            cart.push_back(ci);
        }

        update_stock_file(pit->id, -qty);
        cout << "Added " << qty << " x " << pit->name << " to cart!" << endl;
        pause();
    }
}

void display_cart(vector<CartItem>& cart) {
    while (true) {
        if (cart.empty()) {
            cout << "Cart is empty." << endl;
            pause();
            return;
        }

        system("cls");
        cout << fixed << setprecision(2);
        cout << string(70, '-') << endl;
        cout << "                      SHOPPING CART" << endl;
        cout << string(70, '-') << endl;
        cout << left << setw(5) << "ID"
             << left << setw(30) << "Name"
             << right << setw(10) << "Price"
             << right << setw(10) << "Qty"
             << right << setw(10) << "Total" << endl;
        cout << string(70, '-') << endl;

        double subtotal = 0.0;
        for (const auto& item : cart) {
            double item_total = item.price * item.quantity;
            subtotal += item_total;
            string disp_name = item.name.substr(0, 29);
            cout << left << setw(5) << item.id
                 << left << setw(30) << disp_name
                 << right << setw(10) << item.price
                 << right << setw(10) << item.quantity
                 << right << setw(10) << item_total << endl;
        }

        cout << string(70, '-') << endl;
        cout << "Subtotal: $" << right << setw(10) << subtotal << endl;
        cout << string(70, '-') << endl;

        cout << "\n1. Remove Item" << endl;
        cout << "2. Finish and Checkout" << endl;
        cout << "3. Back to POS Menu" << endl;
        cout << "Enter choice: ";

        int opt;
        if (!(cin >> opt)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (opt == 3) {
            return;
        }

        if (opt == 2) {
            return;
        }

        if (opt != 1) {
            continue;
        }

        cout << "Enter ID of item to remove quantity from: ";
        int rid;
        if (!(cin >> rid)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        auto it = find_if(cart.begin(), cart.end(), [rid](const CartItem& c) { return c.id == rid; });
        if (it == cart.end()) {
            cout << "Item not found in cart." << endl;
            pause();
            continue;
        }

        cout << "Enter quantity to remove: ";
        int rq;
        if (!(cin >> rq)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (rq <= 0) {
            cout << "Quantity must be positive." << endl;
            pause();
            continue;
        }

        int to_add_back = min(rq, it->quantity);
        update_stock_file(it->id, to_add_back);

        if (rq >= it->quantity) {
            cart.erase(it);
            cout << "Item completely removed from cart." << endl;
        } else {
            it->quantity -= rq;
            cout << "Removed " << rq << " from cart. Remaining quantity: " << it->quantity << endl;
        }

        pause();
    }
}

void pos_menu(vector<CartItem>& cart, bool& running) {
    bool in_pos = true;
    string current_filter = "";
    string current_cat = "All";

    while (in_pos) {
        system("cls");
        cout << fixed << setprecision(2);
        double sub = calculate_subtotal(cart);

        cout << "\n--- POINT OF SALE SYSTEM ---" << endl;
        cout << "Current Cart Total: $" << sub << endl;
        cout << "Items in Cart: " << cart.size() << endl;
        cout << "1. View/Add Products" << endl;
        cout << "2. View/Modify Cart" << endl;
        cout << "3. Checkout" << endl;
        cout << "4. Clear Cart" << endl;
        cout << "5. Back to Main Menu" << endl;
        cout << "6. Exit Program" << endl;
        cout << "Enter choice: ";

        int ch;
        cin >> ch;

        if (ch == 6) {
            clear_cart(cart);
            running = false;
            return;
        }

        if (ch == 5) {
            in_pos = false;
            continue;
        }

        if (ch == 1) {
            handle_view_products(current_filter, current_cat, cart);
        } else if (ch == 2) {
            display_cart(cart);
        } else if (ch == 3) {
            if (cart.empty()) {
                system("cls");
                cout << "Cart is empty. Add items before checkout." << endl;
                pause();
                continue;
            }

            // Calculate totals
            double subtotal_val = calculate_subtotal(cart);

            // Ask for discount
            char discount_choice;
            cout << "Is the customer a Senior Citizen or PWD? (20% discount) (y/n): ";
            cin >> discount_choice;
            bool apply_discount = (discount_choice == 'y' || discount_choice == 'Y');

            double discount_val = apply_discount ? subtotal_val * 0.2 : 0.0;
            double fees_val = 20.0; // Fixed service fee
            double total_val = subtotal_val - discount_val + fees_val;

            // Get payment
            double cash_val;
            cout << fixed << setprecision(2);
            cout << "\n=== CHECKOUT SUMMARY ===" << endl;
            cout << "Subtotal: $" << subtotal_val << endl;
            if (apply_discount) {
                cout << "Discount (20%): -$" << discount_val << endl;
                cout << "After Discount: $" << (subtotal_val - discount_val) << endl;
            }
            cout << "Service Fee: $" << fees_val << endl;
            cout << "TOTAL DUE: $" << total_val << endl;
            cout << "\nEnter cash amount received: $";
            cin >> cash_val;

            if (cash_val < total_val) {
                cout << "Insufficient payment! Transaction cancelled." << endl;
                pause();
                continue;
            }

            double change_val = cash_val - total_val;

            // Generate timestamp
            time_t now_t = time(nullptr);
            tm* ltm = localtime(&now_t);
            char ts_buf[20];
            strftime(ts_buf, sizeof(ts_buf), "%Y-%m-%d %H:%M:%S", ltm);
            string ts_str(ts_buf);

            // Get next transaction ID
            int transaction_id = get_next_trans_id();

            // Save transaction
            save_transaction_to_file(subtotal_val, discount_val, fees_val, total_val,
                                     cash_val, change_val, cart, ts_str);

            // Generate receipt
            string receipt_file = generate_receipt(subtotal_val, discount_val, fees_val, total_val,
                                                   cash_val, change_val, cart, ts_str, transaction_id);

            // Display receipt
            system("cls");
            cout << "\n=== TRANSACTION COMPLETED ===" << endl;
            cout << "Transaction ID: " << transaction_id << endl;
            cout << "Total: $" << total_val << endl;
            cout << "Cash: $" << cash_val << endl;
            cout << "Change: $" << change_val << endl;
            cout << "Receipt saved to: " << receipt_file << endl;
            cout << "\nPrinting receipt..." << endl;

            // Display receipt content
            display_receipt(receipt_file);

            // Clear cart
            cart.clear();

            cout << "\nTransaction completed successfully!" << endl;
            pause();

        } else if (ch == 4) {
            char confirm;
            cout << "Are you sure you want to clear the cart? (y/n): ";
            cin >> confirm;
            if (confirm == 'y' || confirm == 'Y') {
                clear_cart(cart);
                system("cls");
                cout << "Cart cleared." << endl;
                pause();
            }
        }
    }
}

void stock_menu(bool& running) {
    bool in_stock = true;
    while (in_stock) {
        system("cls");
        cout << "\n--- Stock Management ---" << endl;
        cout << "1. List and Adjust Stock" << endl;
        cout << "2. Back to Main Menu" << endl;
        cout << "3. Exit Program" << endl;
        cout << "Enter choice: ";

        int ch;
        cin >> ch;

        if (ch == 3) {
            running = false;
            return;
        }

        if (ch == 2) {
            in_stock = false;
            return;
        }

        if (ch != 1) continue;

        auto prods = load_products_from_file();
        if (prods.empty()) {
            system("cls");
            cout << "No products available." << endl;
            pause();
            continue;
        }

        cout << fixed << setprecision(2);
        cout << string(80, '-') << endl;
        cout << "                      PRODUCT INVENTORY" << endl;
        cout << string(80, '-') << endl;
        cout << left << setw(5) << "ID"
             << "| "
             << left << setw(30) << "Name"
             << "| "
             << right << setw(10) << "Price"
             << "| "
             << right << setw(10) << "Stock"
             << "| "
             << left << setw(15) << "Category"
             << "|" << endl;
        cout << string(80, '-') << endl;

        for (const auto& p : prods) {
            string disp_name = p.name.substr(0, 29);
            cout << left << setw(5) << p.id
                 << "| "
                 << left << setw(30) << disp_name
                 << "| "
                 << right << setw(10) << p.price
                 << "| "
                 << right << setw(10) << p.stock
                 << "| "
                 << left << setw(15) << p.category
                 << "|" << endl;
        }
        cout << string(80, '-') << endl;

        cout << "\nEnter product ID to adjust stock (0 to cancel): ";
        int pid;
        cin >> pid;

        if (pid == 0) continue;

        auto pit = find_if(prods.begin(), prods.end(), [pid](const Product& p) { return p.id == pid; });
        if (pit == prods.end()) {
            system("cls");
            cout << "Product not found." << endl;
            pause();
            continue;
        }

        cout << "Product: " << pit->name << endl;
        cout << "Current stock: " << pit->stock << endl;
        cout << "1. Add stock" << endl;
        cout << "2. Remove stock" << endl;
        cout << "Enter choice: ";

        int ac;
        cin >> ac;

        if (ac != 1 && ac != 2) continue;

        cout << "Enter quantity: ";
        int aq;
        cin >> aq;

        if (aq <= 0) {
            cout << "Quantity must be positive." << endl;
            pause();
            continue;
        }

        int change = (ac == 1 ? aq : -aq);

        // Check if removing more than available
        if (ac == 2 && aq > pit->stock) {
            cout << "Cannot remove more than available stock!" << endl;
            pause();
            continue;
        }

        update_stock_file(pid, change);
        system("cls");
        cout << "Stock updated successfully!" << endl;
        cout << "New stock for " << pit->name << ": " << (pit->stock + change) << endl;
        pause();
    }
}

void stats_menu(bool& running) {
    system("cls");

    // Load products
    vector<Product> prods = load_products_from_file();
    double total_stock_value = 0.0;
    int low_stock_count = 0;

    for (const auto& p : prods) {
        total_stock_value += p.price * p.stock;
        if (p.stock < 10) low_stock_count++;
    }

    // Load transactions
    ifstream file(TRANSACTIONS_FILE);
    if (!file.is_open()) {
        cout << "No transactions file found." << endl;
        pause();
        return;
    }

    double total_earnings = 0.0;
    int total_trans = 0;
    double today_sales = 0.0;

    // Get today's date
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);
    char today_buf[11];
    strftime(today_buf, sizeof(today_buf), "%Y-%m-%d", ltm);
    string today_date(today_buf);

    vector<string> trans_lines;
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;
        trans_lines.push_back(line);
    }
    file.close();

    // Process transactions
    for (const string& l : trans_lines) {
        size_t q1 = l.find('"');
        if (q1 == string::npos) continue;

        size_t q2 = l.find('"', q1 + 1);
        if (q2 == string::npos) continue;

        string before_items = l.substr(0, q1);
        string ts = l.substr(q2 + 1);

        stringstream ss_before(before_items);
        string f;
        int field_count = 0;
        double this_total = 0.0;

        while (getline(ss_before, f, ',')) {
            field_count++;
            if (field_count == 5) { // Total field
                try {
                    this_total = stod(f);
                } catch (...) {
                    this_total = 0.0;
                }
                break;
            }
        }

        total_earnings += this_total;
        total_trans++;

        // Check if transaction is from today
        string ts_date = ts.substr(0, 10);
        if (ts_date == today_date) {
            today_sales += this_total;
        }
    }

    // Display statistics
    cout << fixed << setprecision(2);
    cout << "\n--- BUSINESS STATISTICS ---" << endl;
    cout << string(40, '=') << endl;
    cout << "FINANCIAL SUMMARY:" << endl;
    cout << "Total Earnings: $" << total_earnings << endl;
    cout << "Today's Sales: $" << today_sales << endl;
    cout << "Total Transactions: " << total_trans << endl;
    cout << string(40, '-') << endl;
    cout << "INVENTORY SUMMARY:" << endl;
    cout << "Total Stock Value: $" << total_stock_value << endl;
    cout << "Low Stock Items (<10): " << low_stock_count << endl;

    if (low_stock_count > 0) {
        cout << "\nLOW STOCK ITEMS:" << endl;
        for (const auto& p : prods) {
            if (p.stock < 10) {
                cout << "  " << p.name << " (ID: " << p.id << "): " << p.stock << " units" << endl;
            }
        }
    }

    cout << string(40, '-') << endl;
    cout << "RECENT TRANSACTIONS (last 5):" << endl;

    if (trans_lines.empty()) {
        cout << "No transactions yet." << endl;
    } else {
        int n = trans_lines.size();
        int start = max(0, n - 5);

        for (int i = start; i < n; ++i) {
            const string& l = trans_lines[i];
            size_t q1 = l.find('"');
            if (q1 == string::npos) continue;

            size_t q2 = l.find('"', q1 + 1);
            if (q2 == string::npos) continue;

            string before = l.substr(0, q1);
            string ts = l.substr(q2 + 1);

            stringstream ssb(before);
            string fid, ftotal;
            getline(ssb, fid, ',');

            string dummy;
            for (int j = 0; j < 3; ++j) getline(ssb, dummy, ',');
            getline(ssb, ftotal, ',');

            int iid;
            double ttot;
            try {
                iid = stoi(fid);
                ttot = stod(ftotal);
            } catch (...) {
                continue;
            }

            cout << "  #" << iid << " - $" << ttot << " - " << ts << endl;
        }
    }

    cout << string(40, '=') << endl;
    cout << "\n1. Back to Main Menu" << endl;
    cout << "2. Exit Program" << endl;
    cout << "Enter choice: ";

    int ch;
    cin >> ch;
    if (ch == 2) {
        running = false;
    }
}

bool perform_login() {
    system("cls");
    bool logged_in = false;

    while (!logged_in) {
        system("cls");
        cout << "\n--- SYSTEM LOGIN ---" << endl;
        cout << "1. Enter Credentials" << endl;
        cout << "2. Exit Program" << endl;
        cout << "Enter choice: ";

        int login_choice;
        cin >> login_choice;

        if (login_choice == 2) {
            return false;
        }

        if (login_choice == 1) {
            string username, password;
            cout << "Username: ";
            cin >> username;
            cout << "Password: ";
            cin >> password;

            if (username == "admin" && password == "admin123") {
                system("cls");
                cout << "Login successful! Welcome to POS System." << endl;
                pause();
                logged_in = true;
            } else {
                system("cls");
                cout << "Invalid username or password!" << endl;
                pause();
            }
        } else {
            system("cls");
            cout << "Invalid option!" << endl;
            pause();
        }
    }
    return true;
}

int main() {
    init_files();

    if (!perform_login()) {
        return 0;
    }

    vector<CartItem> cart;
    bool running = true;

    while (running) {
        system("cls");
        cout << "\n=== POINT OF SALE SYSTEM ===" << endl;
        cout << "1. POS - Point of Sale" << endl;
        cout << "2. Stock Management" << endl;
        cout << "3. Statistics & Reports" << endl;
        cout << "4. Logout" << endl;
        cout << "5. Exit Program" << endl;
        cout << "Enter choice: ";

        int choice;
        cin >> choice;

        if (choice == 5) {
            clear_cart(cart);
            running = false;
            cout << "Goodbye!" << endl;
            continue;
        }

        if (choice == 1) {
            pos_menu(cart, running);
        } else if (choice == 2) {
            stock_menu(running);
        } else if (choice == 3) {
            stats_menu(running);
        } else if (choice == 4) {
            clear_cart(cart);
            if (!perform_login()) {
                running = false;
            }
        }
    }

    return 0;
}
