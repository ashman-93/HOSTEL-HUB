// laundry.cpp - Module 3: Laundry Management
// Owner: Syed Tayyab Hussain (2026744)
#include "hostelhub.h"
#include <fstream>
#include <iomanip>

const int MAX_ITEMS = 30;
const string ITEM_NAME[ITEM_TYPES] = {"Shirt", "Trouser", "Shalwar Kameez", "Bedsheet", "Towel", "Other"};
const string STATUS_NAME[4] = {"Received", "Washing", "Ready", "Collected"};

int orderId[MAX_ORDERS], orderReg[MAX_ORDERS], orderStatus[MAX_ORDERS];
int items[MAX_ORDERS][ITEM_TYPES], returned[MAX_ORDERS][ITEM_TYPES];
int orderCount = 0;
int itemRate[ITEM_TYPES] = {40, 40, 60, 80, 30, 50};   // Rs per item

static int calcOrder(const int *row, int &qty) {       // pointer to item row + ref qty
    qty = 0; int rs = 0;
    for (int t = 0; t < ITEM_TYPES; t++) { qty += *(row + t); rs += *(row + t) * itemRate[t]; }
    return rs;
}
static int searchOrder(int low, int high, int key) {   // recursive binary search
    if (low > high) return -1;
    int mid = (low + high) / 2;
    return (orderId[mid] == key) ? mid : (key < orderId[mid] ? searchOrder(low, mid - 1, key) : searchOrder(mid + 1, high, key));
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
    cout << "[My laundry for " << getStudentName(s) << " - coming soon]\n";
}

void laundryStaffMenu() {
    cout << "[Laundry orders - coming soon]\n";
}

int getLaundryTotal(int s) {
    int reg = getStudentRegNo(s), total = 0, qty = 0;
    for (int i = 0; i < orderCount; i++) if (reg != 0 && orderReg[i] == reg) total += calcOrder(items[i], qty);
    return total;
}
