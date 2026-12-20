// billing.cpp - Module 4: Billing and Reports
// Owner: Syed Umar Farooq (2026745)
#include "hostelhub.h"
#include <cstdlib>    // exit
#include <fstream>
#include <iomanip>

int dailyRate = 450, guestRate = 300, fixedCharges = 1500;

const int MAX_COMPLAINTS = 200;
int complaintStudent[MAX_COMPLAINTS];
string complaintCategory[MAX_COMPLAINTS];
string complaintText[MAX_COMPLAINTS];
int complaintResolved[MAX_COMPLAINTS];   // 0 open, 1 resolved
int complaintCount = 0;

string mealName[3] = {"Breakfast", "Lunch", "Dinner"};
int ratingSum[3] = {0, 0, 0};
int ratingCount[3] = {0, 0, 0};

// keeps asking until user types a number between low and high
int getNumber(int low, int high) {
    int x;
    cin >> x;
    while (cin.fail() || x < low || x > high) {
        if (cin.eof()) exit(0);   // input closed (Ctrl+Z): stop instead of looping forever
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Wrong input, try again: ";
        cin >> x;
    }
    cin.ignore(1000, '\n');
    return x;
}

void loadBilling() {
    char c;
    ifstream sf("data/settings.txt");
    int d, g, f;
    if (sf >> d >> c >> g >> c >> f) {
        dailyRate = d;
        guestRate = g;
        fixedCharges = f;
    }
    // ratings are saved on the next 3 lines
    for (int i = 0; i < 3; i++) {
        int sum, count;
        if (sf >> sum >> c >> count) {
            ratingSum[i] = sum;
            ratingCount[i] = count;
        }
    }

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
    total = getDaysIn(s) * dailyRate + getGuestMeals(s) * guestRate + getLaundryTotal(s) + fixedCharges;
}

void saveBilling() {
    ofstream sf("data/settings.txt");
    sf << dailyRate << "," << guestRate << "," << fixedCharges << endl;
    for (int i = 0; i < 3; i++) {
        sf << ratingSum[i] << "," << ratingCount[i] << endl;
    }

    ofstream cf("data/complaints.txt");
    for (int i = 0; i < complaintCount; i++) {
        cf << complaintStudent[i] << "," << complaintCategory[i] << ","
           << complaintText[i] << "," << complaintResolved[i] << endl;
    }

    ofstream bf("data/bills_nov.txt");
    for (int s = 0; s < getStudentCount(); s++) {
        int total = 0;
        calculateBill(s, total);
        bf << getStudentRegNo(s) << "," << getDaysIn(s) << "," << getGuestMeals(s) << ","
           << getLaundryTotal(s) << "," << fixedCharges << "," << total << endl;
    }
}

void showBill(int s) {
    int total = 0;
    calculateBill(s, total);
    saveBilling();

    cout << endl << "========== MONTHLY BILL ==========" << endl;
    cout << "Student: " << getStudentName(s) << " (Reg # " << getStudentRegNo(s) << ")" << endl;
    cout << "----------------------------------" << endl;
    cout << "Mess: " << getDaysIn(s) << " days x " << dailyRate << " = " << getDaysIn(s) * dailyRate << endl;
    cout << "Guests: " << getGuestMeals(s) << " x " << guestRate << " = " << getGuestMeals(s) * guestRate << endl;
    cout << "Laundry: " << getLaundryTotal(s) << endl;
    cout << "Fixed charges: " << fixedCharges << endl;
    cout << "----------------------------------" << endl;
    cout << "TOTAL (Rs): " << total << endl;
    cout << "==================================" << endl;
}

void complaintMenu(int s) {
    int ch;
    do {
        cout << endl << "COMPLAINTS & RATINGS" << endl;
        cout << "1. File complaint" << endl;
        cout << "2. Rate a meal" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: ";
        ch = getNumber(0, 2);

        if (ch == 1) {
            if (complaintCount >= MAX_COMPLAINTS) {
                cout << "Complaint list is full." << endl;
            }
            else {
                string catName;
                cout << "Category (1 Food, 2 Cleanliness, 3 Laundry, 4 Other): ";
                int cat = getNumber(1, 4);
                if (cat == 1) catName = "Food";
                else if (cat == 2) catName = "Cleanliness";
                else if (cat == 3) catName = "Laundry";
                else catName = "Other";

                cout << "Write your complaint: ";
                string txt;
                getline(cin, txt);

                if (txt == "") {
                    cout << "Nothing written, complaint cancelled." << endl;
                }
                else {
                    // comma will mess up the file so replace it
                    for (size_t i = 0; i < txt.length(); i++) {
                        if (txt[i] == ',') txt[i] = ';';
                    }
                    complaintStudent[complaintCount] = getStudentRegNo(s);
                    complaintCategory[complaintCount] = catName;
                    complaintText[complaintCount] = txt;
                    complaintResolved[complaintCount] = 0;
                    complaintCount++;
                    saveBilling();
                    cout << "Complaint filed." << endl;
                }
            }
        }
        else if (ch == 2) {
            cout << "Meal (1 Breakfast, 2 Lunch, 3 Dinner): ";
            int m = getNumber(1, 3);
            cout << "Rating (1-5): ";
            int r = getNumber(1, 5);
            ratingSum[m - 1] = ratingSum[m - 1] + r;
            ratingCount[m - 1]++;
            saveBilling();
            cout << mealName[m - 1] << " average: " << fixed << setprecision(1)
                 << (double)ratingSum[m - 1] / ratingCount[m - 1] << "/5" << endl;
        }
    } while (ch != 0);
}

void wardenReportsMenu() {
    int ch;
    do {
        cout << endl << "WARDEN REPORTS" << endl;
        cout << "1. All bills" << endl;
        cout << "2. Hostel summary" << endl;
        cout << "3. Missing laundry items" << endl;
        cout << "4. Open complaints" << endl;
        cout << "0. Back" << endl;
        cout << "Enter choice: ";
        ch = getNumber(0, 4);
        int n = getStudentCount();

        if (ch == 1) {
            saveBilling();
            int grand = 0;
            cout << endl;
            cout << left << setw(10) << "Reg #" << setw(18) << "Name"
                 << setw(8) << "Days" << "Total" << endl;
            for (int s = 0; s < n; s++) {
                int total = 0;
                calculateBill(s, total);
                grand = grand + total;
                cout << left << setw(10) << getStudentRegNo(s) << setw(18) << getStudentName(s)
                     << setw(8) << getDaysIn(s) << total << endl;
            }
            cout << "Grand total: Rs " << grand << endl;
        }
        else if (ch == 2) {
            int idx[MAX_STUDENTS];
            int outDays[MAX_STUDENTS];
            for (int s = 0; s < n; s++) {
                idx[s] = s;
                outDays[s] = DAYS - getDaysIn(s);
            }
            // bubble sort, most days out first
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - 1 - i; j++) {
                    if (outDays[j] < outDays[j + 1]) {
                        int temp = outDays[j];
                        outDays[j] = outDays[j + 1];
                        outDays[j + 1] = temp;
                        temp = idx[j];
                        idx[j] = idx[j + 1];
                        idx[j + 1] = temp;
                    }
                }
            }
            cout << endl << "HOSTEL SUMMARY" << endl;
            for (int i = 0; i < n; i++) {
                cout << getStudentRegNo(idx[i]) << " " << getStudentName(idx[i])
                     << "  Out: " << outDays[i] << "  In: " << getDaysIn(idx[i]) << endl;
            }
            cout << endl << "Meal ratings:" << endl;
            for (int m = 0; m < 3; m++) {
                cout << mealName[m] << ": ";
                if (ratingCount[m] == 0) {
                    cout << "no ratings yet" << endl;
                }
                else {
                    cout << fixed << setprecision(1) << (double)ratingSum[m] / ratingCount[m] << "/5" << endl;
                }
            }
        }
        else if (ch == 3) {
            ifstream mf("data/missing_items.txt");
            string line;
            int count = 0;
            cout << endl << "MISSING LAUNDRY ITEMS (orderId,regNo,item,count)" << endl;
            while (getline(mf, line)) {
                if (line != "") {
                    cout << line << endl;
                    count++;
                }
            }
            if (count == 0) {
                cout << "No missing items." << endl;
            }
        }
        else if (ch == 4) {
            int open = 0;
            cout << endl << "OPEN COMPLAINTS" << endl;
            for (int i = 0; i < complaintCount; i++) {
                if (complaintResolved[i] == 0) {
                    cout << i + 1 << ". " << complaintStudent[i] << " ("
                         << complaintCategory[i] << "): " << complaintText[i] << endl;
                    open++;
                }
            }
            if (open == 0) {
                cout << "No open complaints." << endl;
            }
            else {
                cout << "Resolve complaint # (0 to skip): ";
                int id = getNumber(0, complaintCount);
                if (id >= 1 && complaintResolved[id - 1] == 0) {
                    complaintResolved[id - 1] = 1;
                    saveBilling();
                    cout << "Complaint " << id << " resolved." << endl;
                }
                else if (id >= 1) {
                    cout << "Complaint " << id << " is already resolved." << endl;
                }
            }
        }
    } while (ch != 0);
}

void setRatesMenu() {
    cout << endl << "Current rates: Daily=" << dailyRate << " Guest=" << guestRate
         << " Fixed=" << fixedCharges << endl;
    cout << "New daily rate: ";
    dailyRate = getNumber(0, 100000);
    cout << "New guest rate: ";
    guestRate = getNumber(0, 100000);
    cout << "New fixed charges: ";
    fixedCharges = getNumber(0, 100000);
    saveBilling();
    cout << "Rates updated." << endl;
}
