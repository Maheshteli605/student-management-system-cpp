/*
 * Student Management System
 * -------------------------
 * A console-based application in C++ that manages student records
 * using file handling for persistent storage and menu-driven operations.
 *
 * Features:
 *   1. Add student
 *   2. Update student
 *   3. Delete student
 *   4. Display all students
 *   5. Search student by roll number
 *   0. Exit
 *
 * Data is stored persistently in "students.txt" using file I/O,
 * so records survive even after the program is closed and reopened.
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

const string FILENAME = "students.txt";

// ---------- Student structure ----------
struct Student {
    int roll;
    string name;
    string branch;
    float marks;
};

// ---------- Function declarations ----------
vector<Student> loadStudents();
void saveStudents(const vector<Student>& students);
void addStudent();
void updateStudent();
void deleteStudent();
void displayStudents();
void searchStudent();
void showMenu();
int getValidInt(const string& prompt);
float getValidFloat(const string& prompt);

// ---------- Main ----------
int main() {
    int choice;

    cout << "=================================================\n";
    cout << "        STUDENT MANAGEMENT SYSTEM (C++)          \n";
    cout << "=================================================\n";

    do {
        showMenu();
        choice = getValidInt("Enter your choice: ");

        switch (choice) {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: displayStudents(); break;
            case 5: searchStudent(); break;
            case 0: cout << "\nExiting... Thank you for using the system!\n"; break;
            default: cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}

// ---------- Menu Display ----------
void showMenu() {
    cout << "\n-------------------------------------------------\n";
    cout << "1. Add Student\n";
    cout << "2. Update Student\n";
    cout << "3. Delete Student\n";
    cout << "4. Display All Students\n";
    cout << "5. Search Student by Roll Number\n";
    cout << "0. Exit\n";
    cout << "-------------------------------------------------\n";
}

// ---------- Input Validation Helpers ----------
int getValidInt(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

float getValidFloat(const string& prompt) {
    float value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a valid number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

// ---------- File Handling: Load ----------
vector<Student> loadStudents() {
    vector<Student> students;
    ifstream file(FILENAME);
    string line;

    if (!file) return students; // No file yet, return empty list

    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string rollStr, name, branch, marksStr;

        getline(ss, rollStr, '|');
        getline(ss, name, '|');
        getline(ss, branch, '|');
        getline(ss, marksStr, '|');

        Student s;
        s.roll = stoi(rollStr);
        s.name = name;
        s.branch = branch;
        s.marks = stof(marksStr);

        students.push_back(s);
    }

    file.close();
    return students;
}

// ---------- File Handling: Save ----------
void saveStudents(const vector<Student>& students) {
    ofstream file(FILENAME, ios::trunc); // Overwrite file with updated data

    for (const auto& s : students) {
        file << s.roll << "|" << s.name << "|" << s.branch << "|" << s.marks << "\n";
    }

    file.close();
}

// ---------- Add Student ----------
void addStudent() {
    vector<Student> students = loadStudents();
    Student s;

    cout << "\n--- Add New Student ---\n";
    s.roll = getValidInt("Enter Roll Number: ");

    // Check for duplicate roll number
    for (const auto& existing : students) {
        if (existing.roll == s.roll) {
            cout << "A student with this roll number already exists!\n";
            return;
        }
    }

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Branch: ";
    getline(cin, s.branch);

    s.marks = getValidFloat("Enter Marks: ");

    students.push_back(s);
    saveStudents(students);

    cout << "\nStudent added successfully!\n";
}

// ---------- Update Student ----------
void updateStudent() {
    vector<Student> students = loadStudents();
    int roll = getValidInt("\nEnter Roll Number of student to update: ");

    bool found = false;
    for (auto& s : students) {
        if (s.roll == roll) {
            found = true;
            cout << "Student found: " << s.name << "\n";

            cout << "Enter new Name (" << s.name << "): ";
            string name;
            getline(cin, name);
            if (!name.empty()) s.name = name;

            cout << "Enter new Branch (" << s.branch << "): ";
            string branch;
            getline(cin, branch);
            if (!branch.empty()) s.branch = branch;

            s.marks = getValidFloat("Enter new Marks (" + to_string(s.marks) + "): ");

            cout << "\nStudent record updated successfully!\n";
            break;
        }
    }

    if (!found) cout << "\nNo student found with roll number " << roll << ".\n";
    else saveStudents(students);
}

// ---------- Delete Student ----------
void deleteStudent() {
    vector<Student> students = loadStudents();
    int roll = getValidInt("\nEnter Roll Number of student to delete: ");

    bool found = false;
    vector<Student> updated;

    for (const auto& s : students) {
        if (s.roll == roll) {
            found = true;
            continue; // skip this student (i.e. delete)
        }
        updated.push_back(s);
    }

    if (!found) {
        cout << "\nNo student found with roll number " << roll << ".\n";
        return;
    }

    saveStudents(updated);
    cout << "\nStudent record deleted successfully!\n";
}

// ---------- Display All Students ----------
void displayStudents() {
    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    cout << "\n---------------------------------------------------------------\n";
    cout << left << setw(10) << "Roll No" << setw(20) << "Name"
         << setw(15) << "Branch" << setw(10) << "Marks" << "\n";
    cout << "---------------------------------------------------------------\n";

    for (const auto& s : students) {
        cout << left << setw(10) << s.roll << setw(20) << s.name
             << setw(15) << s.branch << setw(10) << s.marks << "\n";
    }

    cout << "---------------------------------------------------------------\n";
    cout << "Total Students: " << students.size() << "\n";
}

// ---------- Search Student ----------
void searchStudent() {
    vector<Student> students = loadStudents();
    int roll = getValidInt("\nEnter Roll Number to search: ");

    for (const auto& s : students) {
        if (s.roll == roll) {
            cout << "\n--- Student Found ---\n";
            cout << "Roll No : " << s.roll << "\n";
            cout << "Name    : " << s.name << "\n";
            cout << "Branch  : " << s.branch << "\n";
            cout << "Marks   : " << s.marks << "\n";
            return;
        }
    }

    cout << "\nNo student found with roll number " << roll << ".\n";
}
