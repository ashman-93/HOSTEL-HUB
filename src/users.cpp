// users.cpp - Module 1: User Management
// Owner: Ashman Shabir Awan (2026140)
// Data owned here: student, staff and warden accounts.
#include "hostelhub.h"
#include <cstdlib>    // exit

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

// Removes a hidden '\r' that Windows may leave at the end of a line
void trimCR(string &s) {
    if (!s.empty() && s[s.size() - 1] == '\r') s.erase(s.size() - 1);
}

// Replaces commas with spaces, so a name like "Khan, Ali" can't break students.txt
void removeCommas(string &s) {
    for (size_t i = 0; i < s.length(); i++)
        if (s[i] == ',') s[i] = ' ';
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
        if (cin.eof()) exit(0);   // input closed (Ctrl+Z): stop instead of looping forever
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
    if (r <= 0) { cout << "Registration # must be a positive number.\n"; return; }
    if (findStudent(r) != -1) {
        cout << "That registration number already exists.\n";
        return;
    }
    regNo[stuCount] = r;
    cin.ignore();                    // eat the leftover Enter before getline
    cout << "Name: ";     getline(cin, stuName[stuCount]);
    cout << "Room: ";     getline(cin, stuRoom[stuCount]);
    removeCommas(stuName[stuCount]);   // a comma would break the comma-separated file
    removeCommas(stuRoom[stuCount]);
    if (stuName[stuCount] == "" || stuRoom[stuCount] == "") {
        cout << "Name and room cannot be empty. Student not registered.\n";
        return;                         // stuCount not increased, so nothing is added
    }
    cout << "Password (no spaces): "; cin >> stuPass[stuCount];
    cin.ignore(1000, '\n');           // drop anything typed after a space
    stuCount++;
    sortStudents();                  // keep the list in order for binary search
    saveUsers();                     // write the new student to file
    cout << "Student registered.\n";
}

void changePassword() {
    int r = readInt("Registration #: ");
    int s = findStudent(r);
    if (s == -1) { cout << "Not found.\n"; return; }
    cout << "New password (no spaces): ";
    cin >> stuPass[s];
    cin.ignore(1000, '\n');           // drop anything typed after a space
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
