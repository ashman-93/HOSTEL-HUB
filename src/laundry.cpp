// laundry.cpp - Module 3: Laundry Management
// Owner: Syed Tayyab Hussain (2026744)
#include "hostelhub.h"
#include <cstdlib>    // exit
#include <fstream>
#include <iomanip>

const int MAX_ITEMS = 30;
const string ITEM_NAME[ITEM_TYPES] = {"Shirt", "Trouser", "Shalwar Kameez", "Bedsheet", "Towel", "Other"};
const string STATUS_NAME[4] = {"Received", "Washing", "Ready", "Collected"};

int orderId[MAX_ORDERS], orderReg[MAX_ORDERS], orderStatus[MAX_ORDERS];
int items[MAX_ORDERS][ITEM_TYPES], returned[MAX_ORDERS][ITEM_TYPES];
int orderCount = 0;
int itemRate[ITEM_TYPES] = {40, 40, 60, 80, 30, 50};   // Rs per item

static int readNum(const string &msg) {
    int x; cout << msg; while (!(cin >> x)) { if (cin.eof()) exit(0); cin.clear(); cin.ignore(1000, '\n'); cout << "Number: "; } return x;
}
static int calcOrder(const int *row, int &qty) {       // pointer to item row + ref qty
    qty = 0; int rs = 0; for (int t = 0; t < ITEM_TYPES; t++) { qty += *(row + t); rs += *(row + t) * itemRate[t]; } return rs;
}
static int searchOrder(int low, int high, int key) {   // recursive binary search
    if (low > high) return -1;
    int mid = (low + high) / 2;
    return (orderId[mid] == key) ? mid : (key < orderId[mid] ? searchOrder(low, mid - 1, key) : searchOrder(mid + 1, high, key));
}
static int countPending(int i, int reg) {              // recursive pending-item count
    if (i >= orderCount) return 0;
    int qty = 0;
    if (orderStatus[i] != 3 && (reg == 0 || orderReg[i] == reg)) calcOrder(items[i], qty);
    return qty + countPending(i + 1, reg);
}
static void countMissing(int idx, int &miss) {         // missing count by reference
    miss = 0;
    for (int t = 0; orderStatus[idx] == 3 && t < ITEM_TYPES; t++) if (items[idx][t] > returned[idx][t]) miss += items[idx][t] - returned[idx][t];
}
static void printOrderLine(int i) {
    int s = findStudent(orderReg[i]), qty = 0, miss = 0, bill = calcOrder(items[i], qty); countMissing(i, miss);
    cout << " #" << orderId[i] << " | " << orderReg[i] << " " << (s != -1 ? getStudentName(s) : "?")
         << " | " << qty << " pcs | Rs " << bill << " | " << STATUS_NAME[orderStatus[i]]
         << (miss ? " | MISSING: " + to_string(miss) : "") << "\n";
}
static void printReceipt(ostream &out, int idx) {
    int s = findStudent(orderReg[idx]), qty = 0, miss = 0, bill = calcOrder(items[idx], qty); countMissing(idx, miss);
    out << "\n=== LAUNDRY RECEIPT #" << orderId[idx] << " ===\nStudent: "
        << (s != -1 ? getStudentName(s) : "Unknown") << " (" << orderReg[idx] << ") | " << STATUS_NAME[orderStatus[idx]] << "\n";
    for (int t = 0; t < ITEM_TYPES; t++) if (items[idx][t] > 0)
        out << " " << left << setw(15) << ITEM_NAME[t] << right << setw(3) << items[idx][t]
            << " x Rs " << setw(2) << itemRate[t] << " = Rs " << items[idx][t] * itemRate[t] << "\n";
    out << "Total: " << qty << " items | Rs " << bill << "\n";
    if (orderStatus[idx] == 3) out << (miss ? "MISSING ITEMS: " + to_string(miss) : "Return check: All OK") << "\n";
    out << "===========================\n";
}

void loadLaundry() {
    orderCount = 0; char c; ifstream in("data/laundry_orders.txt");
    while (orderCount < MAX_ORDERS && (in >> orderId[orderCount] >> c >> orderReg[orderCount])) {
        for (int t = 0; t < ITEM_TYPES; t++) in >> c >> items[orderCount][t];
        in >> c >> orderStatus[orderCount];
        if (orderStatus[orderCount] < 0 || orderStatus[orderCount] > 3) orderStatus[orderCount] = 0;
        for (int t = 0; t < ITEM_TYPES; t++) returned[orderCount][t] = (orderStatus[orderCount] == 3) ? items[orderCount][t] : 0;
        orderCount++;
    }
    ifstream mf("data/missing_items.txt"); int oid, reg, miss; string type;
    while (mf >> oid >> c >> reg >> c && getline(mf, type, ',') && (mf >> miss)) {
        int idx = searchOrder(0, orderCount - 1, oid);
        for (int t = 0; idx != -1 && t < ITEM_TYPES; t++)
            if (type == ITEM_NAME[t]) returned[idx][t] = (items[idx][t] > miss) ? items[idx][t] - miss : 0;
    }
}

void saveLaundry() {
    ofstream out("data/laundry_orders.txt");
    for (int i = 0; i < orderCount; i++) {
        out << orderId[i] << "," << orderReg[i];
        for (int t = 0; t < ITEM_TYPES; t++) out << "," << items[i][t];
        out << "," << orderStatus[i] << "\n";
    }
    ofstream mf("data/missing_items.txt");
    for (int i = 0; i < orderCount; i++)
        for (int t = 0; orderStatus[i] == 3 && t < ITEM_TYPES; t++)
            if (items[i][t] > returned[i][t])
                mf << orderId[i] << "," << orderReg[i] << "," << ITEM_NAME[t] << "," << (items[i][t] - returned[i][t]) << "\n";
}

void laundryStudentMenu(int s) {
    int reg = getStudentRegNo(s), ch;
    do {
        cout << "\nMY LAUNDRY - " << getStudentName(s) << " (Pending: " << countPending(0, reg) << " | Total: Rs " << getLaundryTotal(s) << ")\n";
        int found = 0;
        for (int i = 0; i < orderCount; i++) if (orderReg[i] == reg) { printOrderLine(i); found++; }
        if (!found) cout << " No laundry orders yet.\n";
        ch = readNum("[1] View receipt  [0] Back\nChoice: ");
        if (ch == 1) {
            int idx = searchOrder(0, orderCount - 1, readNum("Order ID: "));
            if (idx != -1 && orderReg[idx] == reg) printReceipt(cout, idx); else cout << "Order not found.\n";
        }
    } while (ch != 0);
}

void laundryStaffMenu() {
    int ch;
    do {
        cout << "\nLAUNDRY STAFF (Orders: " << orderCount << " | Pending: " << countPending(0, 0) << ")\n"
             << "[1] New order  [2] List  [3] Update status  [4] Return check  [5] Receipt  [0] Back\n";
        ch = readNum("Choice: ");
        if (ch == 1) {
            int reg = readNum("Student reg #: ");
            if (orderCount >= MAX_ORDERS || findStudent(reg) == -1) { cout << "Cannot create order.\n"; continue; }
            int idx = orderCount, total = 0;
            for (int t = 0; t < ITEM_TYPES; t++) { items[idx][t] = 0; returned[idx][t] = 0; }
            for (int t = 0; t < ITEM_TYPES && total < MAX_ITEMS; t++) {
                int c = readNum(" " + ITEM_NAME[t] + " (Rs " + to_string(itemRate[t]) + "): ");
                while (c < 0 || c > MAX_ITEMS - total) c = readNum(" Enter 0-" + to_string(MAX_ITEMS - total) + ": ");
                items[idx][t] = c; total += c;
            }
            if (total == 0) { cout << "Cancelled (0 items).\n"; continue; }
            orderId[idx] = (idx == 0) ? 1001 : orderId[idx - 1] + 1; orderReg[idx] = reg; orderStatus[idx] = 0; orderCount++;
            saveLaundry();
            ofstream rf("data/receipt_" + to_string(orderId[idx]) + ".txt"); if (rf) printReceipt(rf, idx);
            printReceipt(cout, idx);
        } else if (ch == 2) {
            for (int i = 0; i < orderCount; i++) printOrderLine(i);
            if (!orderCount) cout << " No orders yet.\n";
        } else if (ch >= 3 && ch <= 5) {
            int idx = searchOrder(0, orderCount - 1, readNum("Order ID: "));
            if (idx == -1) { cout << "Order not found.\n"; continue; }
            if (ch == 3) {
                int st = readNum("Status (0 Received, 1 Washing, 2 Ready, 3 Collected): ");
                switch (st) {
                    case 0: case 1: case 2: orderStatus[idx] = st; break;
                    case 3: orderStatus[idx] = 3; for (int t = 0; t < ITEM_TYPES; t++) returned[idx][t] = items[idx][t]; break;
                    default: cout << "Invalid status.\n"; continue;
                }
                saveLaundry(); cout << "Status updated to " << STATUS_NAME[st] << ".\n";
            } else if (ch == 4) {
                for (int t = 0; t < ITEM_TYPES; t++) {
                    returned[idx][t] = 0; if (!items[idx][t]) continue;
                    int r = readNum(" " + ITEM_NAME[t] + " returned (of " + to_string(items[idx][t]) + "): ");
                    while (r < 0 || r > items[idx][t]) r = readNum(" Enter 0-" + to_string(items[idx][t]) + ": ");
                    returned[idx][t] = r;
                }
                orderStatus[idx] = 3; int miss = 0; countMissing(idx, miss); saveLaundry();
                cout << (miss ? "FLAGGED: " + to_string(miss) + " missing item(s) saved!\n" : "All items returned.\n");
            } else printReceipt(cout, idx);
        }
    } while (ch != 0);
}

int getLaundryTotal(int s) {
    int reg = getStudentRegNo(s), total = 0, qty = 0;
    for (int i = 0; i < orderCount; i++) if (reg != 0 && orderReg[i] == reg) total += calcOrder(items[i], qty);
    return total;
}
