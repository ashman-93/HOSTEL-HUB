// users.cpp - Module 1: User Management
// Owner: Ashman Shabir Awan (2026140)
// Data owned here: student, staff and warden accounts.
#include "hostelhub.h"

#include <fstream>    // read and write files
#include <iomanip>    // setw, for neat tables
#include <utility>    // swap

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

void loadUsers() {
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
        af.close();
    }

    sortStudents();
}

void saveUsers() {
    // TODO: write every student back to data/students.txt (ofstream, overwrite).
    //       Same for staff and admin.
}

int findStudent(int key) {
    // TODO: recursive binary search on regNo[0 .. stuCount-1]; return index or -1.
    //       Tip: write a helper search(low, high, key) that calls itself.
    return -1;
}

int studentLogin() {
    // TODO: ask for reg #, findStudent(), allow 3 password attempts.
    //       Return the student's index on success, -1 on failure.
    cout << "[Student login not built yet - using demo student]\n";
    return 0;
}

bool staffLogin() {
    // TODO: staff ID + password from staff.txt, 3 attempts.
    cout << "[Staff login not built yet - demo access]\n";
    return true;
}

bool wardenLogin() {
    // TODO: warden password from admin.txt, 3 attempts.
    cout << "[Warden login not built yet - demo access]\n";
    return true;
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


string getStudentName(int s) {
    if (s >= 0 && s < stuCount) return stuName[s];
    return "Demo Student";      // TODO: remove once loading works
}

int getStudentRegNo(int s) {
    if (s >= 0 && s < stuCount) return regNo[s];
    return 0;
}

int getStudentCount() {
    return stuCount;
}
