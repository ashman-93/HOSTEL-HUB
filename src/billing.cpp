// billing.cpp - Module 4: Billing and Reports
// Owner: Syed Umar Farooq (2026745)
// Data owned here: rates, bills, complaints, ratings.
#include "hostelhub.h"
#include <fstream>
#include <iomanip>
#include <utility>

int dailyRate = 450, guestRate = 300, fixedCharges = 1500;   // sample rates (Rs)

const int MAX_COMPLAINTS = 200;
int    complaintStudent[MAX_COMPLAINTS];
string complaintCategory[MAX_COMPLAINTS];
string complaintText[MAX_COMPLAINTS];
int    complaintResolved[MAX_COMPLAINTS];   // 0 = open, 1 = resolved
int    complaintCount = 0;

const string MEAL_LABEL[3] = {"Breakfast", "Lunch", "Dinner"};
int mealRatingSum[3]   = {0, 0, 0};
int mealRatingCount[3] = {0, 0, 0};

static int readBillInt(const string &msg) {
    int x;
    cout << msg;
    while (!(cin >> x)) { cin.clear(); cin.ignore(1000, '\n'); cout << "Enter a number: "; }
    return x;
}

void loadBilling() {
    char c;
    ifstream sf("data/settings.txt");
    int d, g, f;
    if (sf >> d >> c >> g >> c >> f) { dailyRate = d; guestRate = g; fixedCharges = f; }

    complaintCount = 0;
    ifstream cf("data/complaints.txt");
    while (complaintCount < MAX_COMPLAINTS && (cf >> complaintStudent[complaintCount] >> c)) {
        getline(cf, complaintCategory[complaintCount], ',');
        getline(cf, complaintText[complaintCount], ',');
        cf >> complaintResolved[complaintCount];
        complaintCount++;
    }
}

void calculateBill(int s, int &total) {
    total = getDaysIn(s) * dailyRate + getGuestMeals(s) * guestRate
          + getLaundryTotal(s) + fixedCharges;
}

void saveBilling() {
    ofstream sf("data/settings.txt");
    sf << dailyRate << "," << guestRate << "," << fixedCharges << "\n";

    ofstream cf("data/complaints.txt");
    for (int i = 0; i < complaintCount; i++)
        cf << complaintStudent[i] << "," << complaintCategory[i] << ","
           << complaintText[i] << "," << complaintResolved[i] << "\n";

    ofstream bf("data/bills_nov.txt");
    for (int s = 0; s < getStudentCount(); s++) {
        int total = 0;
        calculateBill(s, total);
        bf << getStudentRegNo(s) << "," << getDaysIn(s) << "," << getGuestMeals(s) << ","
           << getLaundryTotal(s) << "," << fixedCharges << "," << total << "\n";
    }
}

void showBill(int s) {
    int days = getDaysIn(s), guests = getGuestMeals(s), laundry = getLaundryTotal(s), total = 0;
    calculateBill(s, total);
    saveBilling();
    cout << "\n=========== MONTHLY BILL ===========\n"
         << "Student: " << getStudentName(s) << " (Reg # " << getStudentRegNo(s) << ")\n"
         << "------------------------------------\n"
         << left << setw(24) << ("Mess (" + to_string(days) + " days x " + to_string(dailyRate) + ")") << right << setw(8) << days * dailyRate << "\n"
         << left << setw(24) << ("Guests (" + to_string(guests) + " x " + to_string(guestRate) + ")") << right << setw(8) << guests * guestRate << "\n"
         << left << setw(24) << "Laundry"       << right << setw(8) << laundry      << "\n"
         << left << setw(24) << "Fixed charges" << right << setw(8) << fixedCharges << "\n"
         << "------------------------------------\n"
         << left << setw(24) << "TOTAL (Rs)"    << right << setw(8) << total        << "\n"
         << "====================================\n";
}

void complaintMenu(int s) {
    int ch;
    do {
        cout << "\nCOMPLAINTS & RATINGS\n [1] File complaint\n [2] Rate a meal (1-5)\n [0] Back\n";
        ch = readBillInt(" Enter choice: ");
        if (ch == 1) {
            if (complaintCount >= MAX_COMPLAINTS) { cout << "Complaint list full.\n"; continue; }
            int cat = readBillInt("Category (1 Food, 2 Cleanliness, 3 Laundry, 4 Other): ");
            string catName;
            switch (cat) {
                case 1: catName = "Food"; break;
                case 2: catName = "Cleanliness"; break;
                case 3: catName = "Laundry"; break;
                case 4: catName = "Other"; break;
                default: cout << "Invalid category.\n"; continue;
            }
            cin.ignore(1000, '\n');
            cout << "Complaint details: ";
            string txt;
            getline(cin, txt);
            if (txt.empty()) { cout << "Empty complaint cancelled.\n"; continue; }
            for (size_t i = 0; i < txt.size(); i++) if (txt[i] == ',') txt[i] = ';';
            complaintStudent[complaintCount]  = getStudentRegNo(s);
            complaintCategory[complaintCount] = catName;
            complaintText[complaintCount]     = txt;
            complaintResolved[complaintCount] = 0;
            complaintCount++;
            saveBilling();
            cout << "Complaint filed.\n";
        } else if (ch == 2) {
            int m = readBillInt("Meal (1 Breakfast, 2 Lunch, 3 Dinner): ");
            int r = readBillInt("Rating (1-5): ");
            if (m < 1 || m > 3 || r < 1 || r > 5) { cout << "Invalid meal or rating.\n"; continue; }
            mealRatingSum[m - 1] += r;
            mealRatingCount[m - 1]++;
            cout << MEAL_LABEL[m - 1] << " average: " << fixed << setprecision(1)
                 << (double)mealRatingSum[m - 1] / mealRatingCount[m - 1] << "/5\n";
        }
    } while (ch != 0);
}

void wardenReportsMenu() {
    int ch;
    do {
        cout << "\nWARDEN REPORTS\n [1] All bills\n [2] Hostel summary (by mess-out days)\n"
             << " [3] Missing laundry items\n [4] Open complaints\n [0] Back\n";
        ch = readBillInt(" Enter choice: ");
        int n = getStudentCount();
        if (ch == 1) {
            saveBilling();
            int grand = 0;
            cout << "\n" << left << setw(10) << "Reg #" << setw(18) << "Name" << right << setw(8) << "DaysIn" << setw(10) << "Total(Rs)" << "\n";
            for (int s = 0; s < n; s++) {
                int total = 0; calculateBill(s, total); grand += total;
                cout << left << setw(10) << getStudentRegNo(s) << setw(18) << getStudentName(s)
                     << right << setw(8) << getDaysIn(s) << setw(10) << total << "\n";
            }
            cout << "Grand total: Rs " << grand << " (saved to data/bills_nov.txt)\n";
        } else if (ch == 2) {
            int idx[MAX_STUDENTS], outDays[MAX_STUDENTS];
            for (int s = 0; s < n; s++) { idx[s] = s; outDays[s] = DAYS - getDaysIn(s); }
            for (int i = 0; i < n - 1; i++)
                for (int j = 0; j < n - 1 - i; j++)
                    if (outDays[j] < outDays[j + 1]) { swap(outDays[j], outDays[j + 1]); swap(idx[j], idx[j + 1]); }
            cout << "\nHOSTEL SUMMARY (sorted by mess-out days)\n";
            for (int i = 0; i < n; i++)
                cout << " " << getStudentRegNo(idx[i]) << " " << left << setw(16) << getStudentName(idx[i])
                     << right << "Out: " << setw(2) << outDays[i] << " days | In: " << getDaysIn(idx[i]) << "\n";
            cout << "Meal ratings: ";
            for (int m = 0; m < 3; m++) {
                cout << MEAL_LABEL[m] << "=";
                if (mealRatingCount[m]) cout << fixed << setprecision(1) << (double)mealRatingSum[m] / mealRatingCount[m] << "/5 ";
                else cout << "N/A ";
            }
            cout << "\n";
        } else if (ch == 3) {
            ifstream mf("data/missing_items.txt");
            string line; int count = 0;
            cout << "\nMISSING LAUNDRY ITEMS (orderId,regNo,item,count)\n";
            while (mf && getline(mf, line)) {
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (!line.empty()) { cout << " " << line << "\n"; count++; }
            }
            if (!count) cout << " No missing items reported.\n";
        } else if (ch == 4) {
            int open = 0;
            cout << "\nOPEN COMPLAINTS\n";
            for (int i = 0; i < complaintCount; i++)
                if (complaintResolved[i] == 0) {
                    cout << " [" << i + 1 << "] " << complaintStudent[i] << " (" << complaintCategory[i] << "): " << complaintText[i] << "\n";
                    open++;
                }
            if (!open) { cout << " No open complaints.\n"; continue; }
            int id = readBillInt("Resolve complaint # (0 to skip): ");
            if (id >= 1 && id <= complaintCount && complaintResolved[id - 1] == 0) {
                complaintResolved[id - 1] = 1;
                saveBilling();
                cout << "Complaint #" << id << " marked resolved.\n";
            }
        }
    } while (ch != 0);
}

void setRatesMenu() {
    cout << "\nCURRENT RATES: Daily=Rs " << dailyRate << ", Guest=Rs " << guestRate << ", Fixed=Rs " << fixedCharges << "\n";
    int d = readBillInt("New daily mess rate (Rs): ");
    int g = readBillInt("New guest meal rate (Rs): ");
    int f = readBillInt("New fixed charges (Rs)  : ");
    if (d < 0 || g < 0 || f < 0) { cout << "Rates cannot be negative.\n"; return; }
    dailyRate = d; guestRate = g; fixedCharges = f;
    saveBilling();
    cout << "Rates updated and saved to data/settings.txt\n";
}