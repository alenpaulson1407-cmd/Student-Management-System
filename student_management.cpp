/*
 * ============================================================
 *  Student Management System
 *  Language  : C++
 *  Author    : Alen A Paulson
 *  Features  : Add | Update | Delete | Display | File Handling
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// ─────────────────────────────────────────────
//  Student structure
// ─────────────────────────────────────────────
struct Student {
    int    id;
    string name;
    string department;
    float  cgpa;
    long long phone;
};

// ─────────────────────────────────────────────
//  Constants
// ─────────────────────────────────────────────
const string DATA_FILE = "students.dat";

// ─────────────────────────────────────────────
//  Utility helpers
// ─────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printHeader(const string& title) {
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════╗\n";
    cout << "  ║   " << left << setw(40) << title << "║\n";
    cout << "  ╚══════════════════════════════════════════╝\n\n";
}

void printTableHeader() {
    cout << "\n  " << string(75, '-') << "\n";
    cout << "  " << left
         << setw(6)  << "ID"
         << setw(20) << "Name"
         << setw(15) << "Department"
         << setw(8)  << "CGPA"
         << setw(15) << "Phone"
         << "\n";
    cout << "  " << string(75, '-') << "\n";
}

void printStudent(const Student& s) {
    cout << "  " << left
         << setw(6)  << s.id
         << setw(20) << s.name
         << setw(15) << s.department
         << setw(8)  << fixed << setprecision(2) << s.cgpa
         << setw(15) << s.phone
         << "\n";
}

// ─────────────────────────────────────────────
//  File I/O
// ─────────────────────────────────────────────
vector<Student> loadStudents() {
    vector<Student> list;
    ifstream fin(DATA_FILE);
    if (!fin.is_open()) return list;

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        istringstream ss(line);
        Student s;
        string cgpa_str, phone_str;
        if (getline(ss, phone_str, '|') &&
            getline(ss, cgpa_str,  '|')) {
            // format: id|name|dept|cgpa|phone
        }

        // Reparse properly
        istringstream ss2(line);
        string token;
        try {
            getline(ss2, token, '|'); s.id         = stoi(token);
            getline(ss2, token, '|'); s.name        = token;
            getline(ss2, token, '|'); s.department  = token;
            getline(ss2, token, '|'); s.cgpa        = stof(token);
            getline(ss2, token, '|'); s.phone       = stoll(token);
            list.push_back(s);
        } catch (...) { /* skip corrupt lines */ }
    }
    fin.close();
    return list;
}

void saveStudents(const vector<Student>& list) {
    ofstream fout(DATA_FILE, ios::trunc);
    for (const auto& s : list) {
        fout << s.id         << "|"
             << s.name       << "|"
             << s.department << "|"
             << fixed << setprecision(2) << s.cgpa << "|"
             << s.phone      << "\n";
    }
    fout.close();
}

// ─────────────────────────────────────────────
//  ID helper
// ─────────────────────────────────────────────
int getNextID(const vector<Student>& list) {
    int maxID = 0;
    for (const auto& s : list)
        maxID = max(maxID, s.id);
    return maxID + 1;
}

bool idExists(const vector<Student>& list, int id) {
    for (const auto& s : list)
        if (s.id == id) return true;
    return false;
}

// ─────────────────────────────────────────────
//  1. Add Student
// ─────────────────────────────────────────────
void addStudent() {
    clearScreen();
    printHeader("ADD NEW STUDENT");

    vector<Student> list = loadStudents();
    Student s;
    s.id = getNextID(list);

    cout << "  Auto-assigned ID : " << s.id << "\n\n";

    cin.ignore();
    cout << "  Enter Name       : "; getline(cin, s.name);
    cout << "  Enter Department : "; getline(cin, s.department);

    cout << "  Enter CGPA       : ";
    while (!(cin >> s.cgpa) || s.cgpa < 0.0f || s.cgpa > 10.0f) {
        cout << "  ✗ Invalid! Enter CGPA (0.0 – 10.0): ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cout << "  Enter Phone No   : ";
    while (!(cin >> s.phone)) {
        cout << "  ✗ Invalid phone number. Try again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    list.push_back(s);
    saveStudents(list);

    cout << "\n  ✔ Student added successfully! (ID: " << s.id << ")\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  2. Display All Students
// ─────────────────────────────────────────────
void displayAllStudents() {
    clearScreen();
    printHeader("ALL STUDENTS");

    vector<Student> list = loadStudents();

    if (list.empty()) {
        cout << "  ✗ No student records found.\n";
        pauseScreen();
        return;
    }

    printTableHeader();
    for (const auto& s : list) printStudent(s);
    cout << "  " << string(75, '-') << "\n";
    cout << "\n  Total records: " << list.size() << "\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  3. Search Student by ID
// ─────────────────────────────────────────────
void searchStudent() {
    clearScreen();
    printHeader("SEARCH STUDENT");

    int id;
    cout << "  Enter Student ID to search: ";
    cin >> id;

    vector<Student> list = loadStudents();
    bool found = false;

    for (const auto& s : list) {
        if (s.id == id) {
            printTableHeader();
            printStudent(s);
            cout << "  " << string(75, '-') << "\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\n  ✗ Student with ID " << id << " not found.\n";

    pauseScreen();
}

// ─────────────────────────────────────────────
//  4. Update Student
// ─────────────────────────────────────────────
void updateStudent() {
    clearScreen();
    printHeader("UPDATE STUDENT RECORD");

    int id;
    cout << "  Enter Student ID to update: ";
    cin >> id;

    vector<Student> list = loadStudents();
    bool found = false;

    for (auto& s : list) {
        if (s.id == id) {
            found = true;
            cout << "\n  Current record:\n";
            printTableHeader();
            printStudent(s);
            cout << "  " << string(75, '-') << "\n\n";
            cout << "  Enter new details (press Enter to keep existing):\n\n";

            cin.ignore();
            string input;

            cout << "  Name [" << s.name << "]: ";
            getline(cin, input);
            if (!input.empty()) s.name = input;

            cout << "  Department [" << s.department << "]: ";
            getline(cin, input);
            if (!input.empty()) s.department = input;

            cout << "  CGPA [" << fixed << setprecision(2) << s.cgpa << "]: ";
            getline(cin, input);
            if (!input.empty()) {
                try { float v = stof(input); if (v >= 0 && v <= 10) s.cgpa = v; }
                catch (...) { cout << "  ✗ Invalid CGPA, keeping old value.\n"; }
            }

            cout << "  Phone [" << s.phone << "]: ";
            getline(cin, input);
            if (!input.empty()) {
                try { s.phone = stoll(input); }
                catch (...) { cout << "  ✗ Invalid phone, keeping old value.\n"; }
            }

            break;
        }
    }

    if (!found) {
        cout << "\n  ✗ Student with ID " << id << " not found.\n";
    } else {
        saveStudents(list);
        cout << "\n  ✔ Student record updated successfully!\n";
    }

    pauseScreen();
}

// ─────────────────────────────────────────────
//  5. Delete Student
// ─────────────────────────────────────────────
void deleteStudent() {
    clearScreen();
    printHeader("DELETE STUDENT RECORD");

    int id;
    cout << "  Enter Student ID to delete: ";
    cin >> id;

    vector<Student> list = loadStudents();
    auto it = find_if(list.begin(), list.end(),
                      [id](const Student& s){ return s.id == id; });

    if (it == list.end()) {
        cout << "\n  ✗ Student with ID " << id << " not found.\n";
    } else {
        cout << "\n  Found record:\n";
        printTableHeader();
        printStudent(*it);
        cout << "  " << string(75, '-') << "\n";

        char confirm;
        cout << "\n  Are you sure you want to delete? (y/n): ";
        cin >> confirm;

        if (tolower(confirm) == 'y') {
            list.erase(it);
            saveStudents(list);
            cout << "\n  ✔ Student deleted successfully!\n";
        } else {
            cout << "\n  ✗ Delete cancelled.\n";
        }
    }

    pauseScreen();
}

// ─────────────────────────────────────────────
//  6. Display Statistics
// ─────────────────────────────────────────────
void showStats() {
    clearScreen();
    printHeader("STUDENT STATISTICS");

    vector<Student> list = loadStudents();

    if (list.empty()) {
        cout << "  ✗ No records to analyse.\n";
        pauseScreen();
        return;
    }

    float total = 0, highest = list[0].cgpa, lowest = list[0].cgpa;
    Student* topper = &list[0];

    for (auto& s : list) {
        total += s.cgpa;
        if (s.cgpa > highest) { highest = s.cgpa; topper = &s; }
        if (s.cgpa < lowest)    lowest  = s.cgpa;
    }

    cout << "  Total Students   : " << list.size()            << "\n";
    cout << "  Average CGPA     : " << fixed << setprecision(2) << total / list.size() << "\n";
    cout << "  Highest CGPA     : " << highest << "  (" << topper->name << ")\n";
    cout << "  Lowest CGPA      : " << lowest  << "\n";

    pauseScreen();
}

// ─────────────────────────────────────────────
//  Main Menu
// ─────────────────────────────────────────────
void showMenu() {
    clearScreen();
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════╗\n";
    cout << "  ║       STUDENT MANAGEMENT SYSTEM          ║\n";
    cout << "  ║          C++ | File Handling             ║\n";
    cout << "  ╠══════════════════════════════════════════╣\n";
    cout << "  ║                                          ║\n";
    cout << "  ║   1.  Add Student                        ║\n";
    cout << "  ║   2.  Display All Students               ║\n";
    cout << "  ║   3.  Search Student by ID               ║\n";
    cout << "  ║   4.  Update Student Record              ║\n";
    cout << "  ║   5.  Delete Student Record              ║\n";
    cout << "  ║   6.  View Statistics                    ║\n";
    cout << "  ║   0.  Exit                               ║\n";
    cout << "  ║                                          ║\n";
    cout << "  ╚══════════════════════════════════════════╝\n";
    cout << "\n  Enter your choice: ";
}

// ─────────────────────────────────────────────
//  Entry Point
// ─────────────────────────────────────────────
int main() {
    int choice;

    do {
        showMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {
            case 1: addStudent();        break;
            case 2: displayAllStudents();break;
            case 3: searchStudent();     break;
            case 4: updateStudent();     break;
            case 5: deleteStudent();     break;
            case 6: showStats();         break;
            case 0:
                clearScreen();
                cout << "\n  Thank you for using Student Management System!\n\n";
                break;
            default:
                cout << "\n  ✗ Invalid choice. Try again.\n";
                pauseScreen();
        }

    } while (choice != 0);

    return 0;
}
