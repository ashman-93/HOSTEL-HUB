// mess.cpp - Module 2: Mess Management
// Owner: Maaz Gohar (2026320)
// Data owned here: attendance[student][day], guest meals, weekly menu.
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;
#include "hostelhub.h"
#include <cstdlib>    // exit

// Rows are matched to students by REG #, not by list position, so registering
// or removing a student never moves someone's attendance to another student.
int    messReg[MAX_STUDENTS];             // reg # that owns each row
int    attendance[MAX_STUDENTS][DAYS];    // 1 = IN, 0 = OUT
int    guestMeals[MAX_STUDENTS];
int    messCount = 0;                     // rows in use
string menu[7][3];                        // day x (breakfast, lunch, dinner)


// Settings for this module (MAX_STUDENTS and DAYS come from hostelhub.h)
const int TODAY         = 16;   // pretend today = Mon 16 Nov, so tomorrow = Tue 17 Nov
const int FIRST_DAY_COL = 6;    // 1 Nov 2026 is a Sunday: Mon=0 ... Sun=6
const int MEAL_RATE     = 150;  // Rs per meal, for the "meals saved" estimate
const int MAX_GUESTS    = 10;   // guest meals one student may request per month

const string DAY_NAMES[7]  = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
const string MEAL_NAMES[3] = {"Breakfast", "Lunch", "Dinner"};


// Finds the mess row for student index s (looked up by reg #).
// A student with no row yet (e.g. just registered) gets a new row: all IN, 0 guests.
int messRow(int s) {
    int reg = getStudentRegNo(s);
    for (int r = 0; r < messCount; r++)
        if (messReg[r] == reg) return r;
    if (messCount >= MAX_STUDENTS) return 0;     // full (should not happen)
    int r = messCount++;
    messReg[r] = reg;
    guestMeals[r] = 0;
    for (int d = 0; d < DAYS; d++) attendance[r][d] = 1;
    return r;
}

// RECURSIVE: how many days in a row, ending at 'day', the student in row r was OUT.
int countOutStreak(int r, int day) {
    if (day < 1) return 0;                       // base case: before the month starts
    if (attendance[r][day - 1] == 1) return 0;   // base case: student was IN
    return 1 + countOutStreak(r, day - 1);       // OUT today + streak before it
}

void loadMess() {
    // 1. Defaults: no rows yet (a student without a row counts as all IN), menu TBD
    messCount = 0;
    for (int d = 0; d < 7; d++)
        for (int k = 0; k < 3; k++) menu[d][k] = "TBD";

    // 2. Each line of mess_nov.txt: regNo guestMeals d1 d2 ... (1 = IN, 0 = OUT)
    ifstream f("data/mess_nov.txt");
    if (f) {
        while (messCount < MAX_STUDENTS && f >> messReg[messCount]) {
            f >> guestMeals[messCount];
            for (int d = 0; d < DAYS; d++) f >> attendance[messCount][d];
            messCount++;
        }
    }

    ifstream m("data/menu.txt");
    if (m) {
        for (int d = 0; d < 7; d++)
            for (int k = 0; k < 3; k++) getline(m, menu[d][k]);
    }
}

void saveMess() {
    ofstream f("data/mess_nov.txt");
    for (int r = 0; r < messCount; r++) {
        f << messReg[r] << ' ' << guestMeals[r];
        for (int d = 0; d < DAYS; d++) f << ' ' << attendance[r][d];
        f << '\n';
    }

    ofstream m("data/menu.txt");
    for (int d = 0; d < 7; d++)
        for (int k = 0; k < 3; k++) m << menu[d][k] << '\n';
}

void messStudentMenu(int s) {
    int r = messRow(s);                                  // this student's row
    int choice;
    do {
        // ---------- calendar ----------
        int in  = getDaysIn(s);
        int out = DAYS - in;

        cout << "\n MESS IN/OUT  -  NOVEMBER 2026        " << getStudentName(s) << "\n";
        cout << " " << string(52, '-') << "\n";
        for (int c = 0; c < 7; c++) cout << setw(5) << DAY_NAMES[c];
        cout << "\n";

        int rows = (FIRST_DAY_COL + DAYS + 6) / 7;     // whole weeks, rounded up
        for (int w = 0; w < rows; w++) {                 // w = week (row of the calendar)
            for (int c = 0; c < 7; c++) {                    // line 1: dates
                int day = w * 7 + c - FIRST_DAY_COL + 1;
                if (day < 1 || day > DAYS) cout << setw(5) << " ";
                else                             cout << setw(5) << day;
            }
            cout << "\n";
            for (int c = 0; c < 7; c++) {                    // line 2: IN / OUT
                int day = w * 7 + c - FIRST_DAY_COL + 1;
                if (day < 1 || day > DAYS) cout << setw(5) << " ";
                else cout << setw(5) << (attendance[r][day - 1] == 1 ? "IN" : "OUT");
            }
            cout << "\n";
        }

        cout << "\n Days in: " << in << "    Days out: " << out
             << "    Current out-streak: " << countOutStreak(r, TODAY) << "\n";
        cout << " Note: changes are allowed from tomorrow onwards.\n";

        // ---------- choice ----------
        cout << "\n [1] Mark day OUT   [2] Mark range OUT   [3] Mark day IN\n"
             << " [4] Guest meal     [0] Back\n\n Enter choice: ";
        if (!(cin >> choice)) { if (cin.eof()) exit(0); cin.clear(); cin.ignore(10000, '\n'); choice = -1; }

        if (choice == 1 || choice == 3) {                    // one day OUT or IN
            int day;
            cout << " Day (1-" << DAYS << "): ";
            if (!(cin >> day)) { if (cin.eof()) exit(0); cin.clear(); cin.ignore(10000, '\n'); day = -1; }

            if (day > TODAY && day <= DAYS) {          // tomorrow onwards only
                attendance[r][day - 1] = (choice == 3) ? 1 : 0;
                saveMess();
                cout << "\n Marked " << (choice == 3 ? "IN: " : "OUT: ") << day << " Nov.\n"
                     << " Saved to data/mess_nov.txt\n";
            } else {
                cout << "\n Not allowed. Choose a day from " << TODAY + 1
                     << " to " << DAYS << ".\n";
            }
        }
        else if (choice == 2) {                              // range OUT
            int from, to;
            cout << " From day : ";
            if (!(cin >> from)) { if (cin.eof()) exit(0); cin.clear(); cin.ignore(10000, '\n'); from = -1; }
            cout << " To day   : ";
            if (!(cin >> to))   { if (cin.eof()) exit(0); cin.clear(); cin.ignore(10000, '\n'); to = -1; }

            if (from <= to && from > TODAY && to <= DAYS) {
                for (int d = from; d <= to; d++) attendance[r][d - 1] = 0;
                saveMess();
                cout << "\n Marked OUT: " << from << " Nov - " << to << " Nov ("
                     << (to - from + 1) << " days). Status: On leave\n"
                     << " Saved to data/mess_nov.txt\n";
            } else {
                cout << "\n Invalid range. Days must be from " << TODAY + 1 << " to "
                     << DAYS << ", and 'from' cannot be after 'to'.\n";
            }
        }
        else if (choice == 4) {                              // guest meals
            int n;
            cout << " You have requested " << guestMeals[r] << " guest meal(s) so far.\n"
                 << " How many more (max " << MAX_GUESTS << " in total)? ";
            if (!(cin >> n)) { if (cin.eof()) exit(0); cin.clear(); cin.ignore(10000, '\n'); n = -1; }

            if (n >= 1 && n <= MAX_GUESTS - guestMeals[r]) {     // no overflow with huge n
                guestMeals[r] += n;
                saveMess();
                cout << "\n Guest meals requested: " << guestMeals[r] << " in total.\n"
                     << " Saved to data/mess_nov.txt\n";
            } else {
                cout << "\n Not allowed. Total guest meals cannot exceed " << MAX_GUESTS << ".\n";
            }
        }
        else if (choice != 0) {
            cout << "\n Invalid choice.\n";
        }
    } while (choice != 0);
}


void messStaffMenu() {
    int choice;
    do {
        // ---------- numbers ----------
        int tomorrow   = TODAY + 1;
        int registered = getStudentCount();
        int outOn[DAYS] = {0};          // outOn[d] = students OUT on day d+1
        int guests  = 0;
        int outDays = 0;
        for (int s = 0; s < registered; s++) {
            int r = messRow(s);
            guests += guestMeals[r];
            for (int d = 0; d < DAYS; d++)
                if (attendance[r][d] == 0) { outOn[d]++; outDays++; }
        }
        int out     = outOn[tomorrow - 1];
        int cookFor = registered - out + guests;
        int saved   = outDays * 3;      // each OUT day saves breakfast, lunch, dinner

        cout << "\n STAFF  -  HEADCOUNT FOR TOMORROW ("
             << DAY_NAMES[(FIRST_DAY_COL + tomorrow - 1) % 7] << " " << tomorrow << " Nov)\n";
        cout << " " << string(45, '-') << "\n";
        cout << " Registered students : " << setw(5) << registered << "\n";
        cout << " Marked OUT          : " << setw(5) << -out << "\n";
        cout << " Guest meals         : " << setw(5) << "+" + to_string(guests) << "\n";
        cout << " " << string(45, '-') << "\n";
        cout << " COOK FOR            : " << setw(5) << cookFor << "\n";

        // 7-day forecast (guests are only added to tomorrow: they are stored per student, not per day)
        cout << "\n Next 7 days:\n ";
        int shown = 0;
        for (int d = tomorrow; d <= DAYS && d < tomorrow + 7; d++) {
            int total = registered - outOn[d - 1] + (d == tomorrow ? guests : 0);
            cout << DAY_NAMES[(FIRST_DAY_COL + d - 1) % 7] << " " << total;
            shown++;
            if (d + 1 <= DAYS && shown < 7) cout << (shown == 4 ? "\n " : " | ");
        }
        cout << "\n";

        cout << "\n Meals saved this month: " << saved
             << "  (est. Rs " << saved * MEAL_RATE << ")\n";

        // ---------- choice ----------
        cout << "\n [1] Edit menu   [2] Laundry orders   [0] Back\n\n Enter choice: ";
        if (!(cin >> choice)) { if (cin.eof()) exit(0); cin.clear(); cin.ignore(10000, '\n'); choice = -1; }

        if (choice == 1) {                                   // view and edit menu[7][3]
            cout << "\n WEEKLY MENU\n " << string(60, '-') << "\n";
            for (int d = 0; d < 7; d++) {
                cout << " [" << d + 1 << "] " << DAY_NAMES[d] << " : ";
                for (int k = 0; k < 3; k++) {
                    cout << menu[d][k];
                    if (k < 2) cout << " | ";
                }
                cout << "\n";
            }

            int d, k;
            cout << "\n Day to edit (1=Mon ... 7=Sun, 0 = cancel): ";
            if (!(cin >> d)) { if (cin.eof()) exit(0); cin.clear(); cin.ignore(10000, '\n'); d = 0; }
            if (d >= 1 && d <= 7) {
                cout << " Meal (1=Breakfast, 2=Lunch, 3=Dinner): ";
                if (!(cin >> k)) { if (cin.eof()) exit(0); cin.clear(); cin.ignore(10000, '\n'); k = 0; }
                if (k >= 1 && k <= 3) {
                    cin.ignore(10000, '\n');                 // remove the Enter left by cin >>
                    cout << " New dish for " << DAY_NAMES[d - 1] << " " << MEAL_NAMES[k - 1] << ": ";
                    string dish;
                    getline(cin, dish);
                    if (!dish.empty()) {
                        menu[d - 1][k - 1] = dish;
                        saveMess();
                        cout << " Menu updated. Saved to data/menu.txt\n";
                    } else {
                        cout << " Nothing entered. Menu not changed.\n";
                    }
                } else {
                    cout << " Invalid meal.\n";
                }
            }
        }
        else if (choice == 2) laundryStaffMenu();            // Module 3
        else if (choice != 0) cout << "\n Invalid choice.\n";
    } while (choice != 0);

}

int getDaysIn(int s) {
    int r = messRow(s);
    int count = 0;
    for (int d = 0; d < DAYS; d++)
        if (attendance[r][d] == 1) count++;
    return count;
}

int getGuestMeals(int s) {
    return guestMeals[messRow(s)];
}
