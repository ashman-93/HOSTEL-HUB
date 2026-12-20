// HostelHub.cpp - HOSTEL-HUB: Smart Mess In/Out, Laundry Tracking & Billing System
// Single-file version: all modules combined. Build with:  g++ HostelHub.cpp -o HostelHub
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <utility>
using namespace std;

// ===================== SHARED (was hostelhub.h) =====================
// hostelhub.h - shared by every module.
// Constants and the function each module provides to the others.
// Change this file only after agreeing with the team.


// ---------- shared constants ----------
const int MAX_STUDENTS = 200;
const int MAX_STAFF    = 20;
const int DAYS         = 30;   // days in November (mess grid)
const int ITEM_TYPES   = 6;    // shirt, trouser, shalwar kameez, bedsheet, towel, other
const int MAX_ORDERS   = 500;

// ---------- Module 1: User Management (users.cpp) ----------
void   loadUsers();                     // read students.txt, staff.txt, admin.txt
void   saveUsers();                     // write them back
int    studentLogin();                  // returns student index, or -1 if login failed
bool   staffLogin();
bool   wardenLogin();
void   wardenUserMenu();                // register / remove / change password
int    findStudent(int regNo);          // recursive binary search: index or -1
string getStudentName(int s);
int    getStudentRegNo(int s);
int    getStudentCount();

// ---------- Module 2: Mess Management (mess.cpp) ----------
void loadMess();
void saveMess();
void messStudentMenu(int s);            // calendar, mark in/out, guest meals
void messStaffMenu();                   // headcount, edit menu
int  getDaysIn(int s);                  // used by billing
int  getGuestMeals(int s);              // used by billing

// ---------- Module 3: Laundry Management (laundry.cpp) ----------
void loadLaundry();
void saveLaundry();
void laundryStudentMenu(int s);         // my orders, receipts, status
void laundryStaffMenu();                // new order, update status, return check
int  getLaundryTotal(int s);            // Rs total of this month's receipts, used by billing

// ---------- Module 4: Billing and Reports (billing.cpp) ----------
void loadBilling();
void saveBilling();
void showBill(int s);
void complaintMenu(int s);              // file complaint, rate meal
void wardenReportsMenu();               // bills, summary, missing items, complaints
void setRatesMenu();


// ===================== MODULE 1: USER MANAGEMENT (was users.cpp) =====================
// users.cpp - Module 1: User Management
// Owner: Ashman Shabir Awan (2026140)
// Data owned here: student, staff and warden accounts.


// Staff register
int    staffId[MAX_STAFF];
string staffName[MAX_STAFF];
string staffPass[MAX_STAFF];
int    staffCount = 0;

// Warden login
string wardenUser = "";
string wardenPass = "";

// Helpers used only in this file
void sortStudents();
int  searchStudent(int low, int high, int key);
bool askPassword(string correct);
int  readInt(string prompt);
void registerStudent();
void removeStudent();
void changePassword();
void listStudents();


// Student data: parallel arrays (only this file touches them).
int    regNo[MAX_STUDENTS];
string stuName[MAX_STUDENTS];
string stuRoom[MAX_STUDENTS];
string stuPass[MAX_STUDENTS];
int    stuCount = 0;

// Removes a hidden '\r' that Windows may leave at the end of a line
void trimCR(string &s) {
    if (!s.empty() && s[s.size() - 1] == '\r') s.erase(s.size() - 1);
}

void loadUsers() {
    // ---- students: regNo,name,room,password ----
    stuCount = 0;
    ifstream in("data/students.txt");
    if (!in) {
        cout << "Warning: data/students.txt not found.\n";
    } else {
        string idText;
        while (stuCount < MAX_STUDENTS && getline(in, idText, ',')) { 
            getline(in, stuName[stuCount], ',');            
            getline(in, stuRoom[stuCount], ',');
            getline(in, stuPass[stuCount], '\n');                       
            trimCR(stuPass[stuCount]);
            regNo[stuCount] = stoi(idText);                   
            stuCount++;                                           
        }
        in.close();
    }
  
    // ---- staff: staffId,name,password ----
    staffCount = 0;
    ifstream sf("data/staff.txt");
    if (!sf) {
        cout << "Warning: data/staff.txt not found.\n";
    } else {
        string idText;
        while (staffCount < MAX_STAFF && getline(sf, idText, ',')) {
            getline(sf, staffName[staffCount], ',');
            getline(sf, staffPass[staffCount], '\n'); // the password, the last field
            trimCR(staffPass[staffCount]);
            staffId[staffCount] = stoi(idText);
            staffCount++; // move to the next free row
        }
        sf.close();
    }

    // ---- warden: username,password ----
    ifstream af("data/admin.txt");
    if (af) {
        getline(af, wardenUser, ',');
        getline(af, wardenPass, '\n');
        trimCR(wardenPass);
        af.close();
    }

    sortStudents();
}


void saveUsers() {
    ofstream out("data/students.txt");
    for (int i = 0; i < stuCount; i++)
        out << regNo[i] << "," << stuName[i] << "," << stuRoom[i] << "," << stuPass[i] << endl;
    out.close();

    ofstream sf("data/staff.txt");
    for (int i = 0; i < staffCount; i++)                                        
        sf << staffId[i] << "," << staffName[i] << "," << staffPass[i] << endl;   
    sf.close();

    ofstream af("data/admin.txt");                                             
    af << wardenUser << "," << wardenPass << endl;                      
    af.close();
}


int findStudent(int key) {
    return searchStudent(0, stuCount - 1, key);
}

int searchStudent(int low, int high, int key) {
    if (low > high) return -1;                     //  base case: not found
    int mid = (low + high) / 2;
    if (regNo[mid] == key) return mid;              //  found it
    if (key < regNo[mid])
        return searchStudent(low, mid - 1, key);        //  search left half
    return searchStudent(mid + 1, high, key);           //  search right half
}

int readInt(string prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {             // true when the user typed letters
        cin.clear();                    //  reset cin's error flag
        cin.ignore(1000, '\n');        //  throw away the bad line
        cout << "Please enter a number: ";
    }
    return x;
}

void sortStudents() {
    for (int pass = 0; pass < stuCount - 1; pass++)
        for (int j = 0; j < stuCount - 1 - pass; j++)
            if (regNo[j] > regNo[j + 1]) {
                swap(regNo[j], regNo[j + 1]);
                swap(stuName[j], stuName[j + 1]);
                swap(stuRoom[j], stuRoom[j + 1]);
                swap(stuPass[j], stuPass[j + 1]);
            }
}

bool askPassword(string correct) {
    string p;
    for (int attempt = 1; attempt <= 3; attempt++) {                
        cout << "Password: ";
        cin >> p;
        if (p == correct) 
        return true;                                     
        cout << "Wrong password. " << 3 - attempt << " attempt(s) left.\n";   
    }
    cout << "Too many wrong attempts.\n";
    return false;                                                      
}

bool staffLogin() {
    int id = readInt("Staff ID: ");
    for (int i = 0; i < staffCount; i++) {       // linear search (staff list is small)
        if (staffId[i] == id) {
            if (askPassword(staffPass[i])) {
                cout << "Welcome, " << staffName[i] << "!\n";
                return true;
            }
            return false;
        }
    }
    cout << "Unknown staff ID.\n";
    return false;
}

bool wardenLogin() {
    string user;
    cout << "Username: ";
    cin >> user;
    if (user != wardenUser) { cout << "Unknown user.\n"; return false; }
    return askPassword(wardenPass);
}

int studentLogin() {
    int r = readInt("Registration #: ");
    int s = findStudent(r);                              
    if (s == -1) {                              
        cout << "No student with that registration number.\n";
        return -1;
    }
    if (askPassword(stuPass[s])) {                      
        cout << "Welcome, " << stuName[s] << "!\n";     
        return s;                              
    }
    return -1;
}



void removeStudent() {
    int r = readInt("Registration # to remove: ");
    int s = findStudent(r);
    if (s == -1) { cout << "Not found.\n"; return; }
    for (int i = s; i < stuCount - 1; i++) {     // shift everyone after s up one place
        regNo[i]   = regNo[i + 1];                 
        stuName[i] = stuName[i + 1];
        stuRoom[i] = stuRoom[i + 1];                        
        stuPass[i] = stuPass[i + 1];
    }
    stuCount--;                                         
    saveUsers();
    cout << "Student removed.\n";
}

void wardenUserMenu() {
    int choice;
    do {
        cout << "\nMANAGE USERS\n [1] Register\n [2] Remove\n [3] Change password\n [4] List\n [0] Back\n";
        choice = readInt(" Enter choice: ");
        switch (choice) {
            case 1: registerStudent(); break;
            case 2: removeStudent(); break;
            case 3: changePassword(); break;
            case 4: listStudents(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void registerStudent() {
    if (stuCount == MAX_STUDENTS) { cout << "Register is full.\n"; return; }
    int r = readInt("New registration #: ");
    if (findStudent(r) != -1) {
        cout << "That registration number already exists.\n";
        return;
    }
    regNo[stuCount] = r;
    cin.ignore();                    // eat the leftover Enter before getline
    cout << "Name: ";     getline(cin, stuName[stuCount]);
    cout << "Room: ";     getline(cin, stuRoom[stuCount]);
    cout << "Password: "; cin >> stuPass[stuCount];
    stuCount++;
    sortStudents();                  // keep the list in order for binary search
    saveUsers();                     // write the new student to file
    cout << "Student registered.\n";
}

void changePassword() {
    int r = readInt("Registration #: ");
    int s = findStudent(r);
    if (s == -1) { cout << "Not found.\n"; return; }
    cout << "New password: ";
    cin >> stuPass[s];
    saveUsers();
    cout << "Password changed.\n";
}


string getStudentName(int s) {
    if (s >= 0 && s < stuCount) return stuName[s];
    return "Unknown";
}

int getStudentRegNo(int s) {
    if (s >= 0 && s < stuCount) return regNo[s];
    return 0;
}

int getStudentCount() {
    return stuCount;
}

void listStudents() {
    if (stuCount == 0) { cout << "No students registered.\n"; return; }
    cout << left << setw(10) << "Reg #" << setw(22) << "Name" << "Room\n";
    for (int i = 0; i < stuCount; i++)                                 
        cout << left << setw(10) << regNo[i]                           
             << setw(22) << stuName[i] << stuRoom[i] << "\n";            
    cout << "Total: " << stuCount << " student(s)\n";
}


// ===================== MODULE 2: MESS MANAGEMENT (was mess.cpp) =====================
// mess.cpp - Module 2: Mess Management
// Owner: Maaz Gohar (2026320)
// Data owned here: attendance[student][day], guest meals, weekly menu.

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
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); choice = -1; }

        if (choice == 1 || choice == 3) {                    // one day OUT or IN
            int day;
            cout << " Day (1-" << DAYS << "): ";
            if (!(cin >> day)) { cin.clear(); cin.ignore(10000, '\n'); day = -1; }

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
            if (!(cin >> from)) { cin.clear(); cin.ignore(10000, '\n'); from = -1; }
            cout << " To day   : ";
            if (!(cin >> to))   { cin.clear(); cin.ignore(10000, '\n'); to = -1; }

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
            if (!(cin >> n)) { cin.clear(); cin.ignore(10000, '\n'); n = -1; }

            if (n >= 1 && guestMeals[r] + n <= MAX_GUESTS) {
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
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); choice = -1; }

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
            if (!(cin >> d)) { cin.clear(); cin.ignore(10000, '\n'); d = 0; }
            if (d >= 1 && d <= 7) {
                cout << " Meal (1=Breakfast, 2=Lunch, 3=Dinner): ";
                if (!(cin >> k)) { cin.clear(); cin.ignore(10000, '\n'); k = 0; }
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


// ===================== MODULE 3: LAUNDRY MANAGEMENT (was laundry.cpp) =====================
// laundry.cpp - Module 3: Laundry Management
// Owner: Syed Tayyab Hussain (2026744)

const int MAX_ITEMS = 30;
const string ITEM_NAME[ITEM_TYPES] = {"Shirt", "Trouser", "Shalwar Kameez", "Bedsheet", "Towel", "Other"};
const string STATUS_NAME[4] = {"Received", "Washing", "Ready", "Collected"};

int orderId[MAX_ORDERS], orderReg[MAX_ORDERS], orderStatus[MAX_ORDERS];
int items[MAX_ORDERS][ITEM_TYPES], returned[MAX_ORDERS][ITEM_TYPES];
int orderCount = 0;
int itemRate[ITEM_TYPES] = {40, 40, 60, 80, 30, 50};   // Rs per item

static int readNum(const string &msg) {
    int x; cout << msg; while (!(cin >> x)) { cin.clear(); cin.ignore(1000, '\n'); cout << "Number: "; } return x;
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
                while (c < 0 || total + c > MAX_ITEMS) c = readNum(" Enter 0-" + to_string(MAX_ITEMS - total) + ": ");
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


// ===================== MODULE 4: BILLING AND REPORTS (was billing.cpp) =====================
// billing.cpp - Module 4: Billing and Reports
// Owner: Syed Umar Farooq (2026745)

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


// ===================== MAIN PROGRAM AND MENUS (was main.cpp) =====================
// main.cpp - program start, main menu and role menus.
// Owner: Module 1 (User Management)

void studentMenu(int s);
void staffMenu();
void wardenMenu();

// Reads a menu choice safely: if letters are typed, asks again instead of quitting.
int readChoice() {
    int x;
    while (!(cin >> x)) {
        cin.clear();               // reset cin's error flag
        cin.ignore(1000, '\n');    // throw away the bad input
        cout << " Please enter a number: ";
    }
    return x;
}

void loadAll() {
    loadUsers();
    loadMess();
    loadLaundry();
    loadBilling();
}

void saveAll() {
    saveUsers();
    saveMess();
    saveLaundry();
    saveBilling();
}

int main() {
    loadAll();
    int choice;
    do {
        cout << "\n==============================================\n";
        cout << "        H O S T E L - H U B\n";
        cout << "   Mess In/Out . Laundry . Billing\n";
        cout << "==============================================\n";
        cout << " [1] Student login\n [2] Staff login\n [3] Warden login\n [0] Exit\n";
        cout << " Enter choice: ";
        choice = readChoice();

        switch (choice) {
            case 1: {
                int s = studentLogin();
                if (s != -1) studentMenu(s);
                break;
            }
            case 2:
                if (staffLogin()) staffMenu();
                break;
            case 3:
                if (wardenLogin()) wardenMenu();
                break;
            case 0:
                saveAll();
                cout << "Data saved. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}

void studentMenu(int s) {
    int choice;
    do {
        cout << "\nSTUDENT MENU - " << getStudentName(s) << "\n";
        cout << " [1] Mess in/out\n [2] My laundry\n [3] My bill\n [4] Complaints and ratings\n [0] Logout\n";
        cout << " Enter choice: ";
        choice = readChoice();
        switch (choice) {
            case 1: messStudentMenu(s);    break;
            case 2: laundryStudentMenu(s); break;
            case 3: showBill(s);           break;
            case 4: complaintMenu(s);      break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void staffMenu() {
    int choice;
    do {
        cout << "\nSTAFF MENU\n [1] Mess: headcount and menu\n [2] Laundry orders\n [0] Logout\n";
        cout << " Enter choice: ";
        choice = readChoice();
        switch (choice) {
            case 1: messStaffMenu();    break;
            case 2: laundryStaffMenu(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void wardenMenu() {
    int choice;
    do {
        cout << "\nWARDEN MENU\n [1] Manage users\n [2] Reports\n [3] Set rates\n [0] Logout\n";
        cout << " Enter choice: ";
        choice = readChoice();
        switch (choice) {
            case 1: wardenUserMenu();    break;
            case 2: wardenReportsMenu(); break;
            case 3: setRatesMenu();      break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}
