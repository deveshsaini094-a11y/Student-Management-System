// Student Management System
// Module 1: Add and update student records
// Module 2: Search and display student details
// Module 3: Enter marks and calculate grades
// Module 4: Generate student result reports

#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
using namespace std;

const int SUBJECTS = 5;
const char FILENAME[] = "students.dat";
const char subjectNames[SUBJECTS][20] = {"Maths", "Physics", "Chemistry", "English", "Computer"};

struct Student {
    int roll;
    char name[50];
    char course[30];
    float marks[SUBJECTS];
    float total;
    float percentage;
    char grade[3];
    int marksEntered;   // 0 = not entered, 1 = entered
};

// ---------- helper functions ----------

// calculates grade from percentage
void findGrade(float p, char g[]) {
    if (p >= 90) strcpy(g, "A+");
    else if (p >= 80) strcpy(g, "A");
    else if (p >= 70) strcpy(g, "B");
    else if (p >= 60) strcpy(g, "C");
    else if (p >= 50) strcpy(g, "D");
    else if (p >= 40) strcpy(g, "E");
    else strcpy(g, "F");
}

// checks if roll number already exists in file
bool rollExists(int roll) {
    ifstream fin(FILENAME, ios::binary);
    Student s;
    while (fin.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
}

void printLine() {
    cout << "------------------------------------------------------------\n";
}

// ---------- Module 1: Add and update ----------

void addStudent() {
    Student s;
    cout << "\n--- Add New Student ---\n";
    cout << "Enter roll number: ";
    cin >> s.roll;

    if (rollExists(s.roll)) {
        cout << "This roll number already exists!\n";
        return;
    }

    cin.ignore();
    cout << "Enter name: ";
    cin.getline(s.name, 50);
    cout << "Enter course: ";
    cin.getline(s.course, 30);

    for (int i = 0; i < SUBJECTS; i++) s.marks[i] = 0;
    s.total = 0;
    s.percentage = 0;
    strcpy(s.grade, "-");
    s.marksEntered = 0;

    ofstream fout(FILENAME, ios::binary | ios::app);
    fout.write((char*)&s, sizeof(s));
    fout.close();

    cout << "Student record added successfully.\n";
}

void updateStudent() {
    int roll;
    cout << "\n--- Update Student ---\n";
    cout << "Enter roll number to update: ";
    cin >> roll;

    fstream file(FILENAME, ios::binary | ios::in | ios::out);
    Student s;
    bool found = false;

    while (file.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            found = true;
            cin.ignore();
            cout << "Current name: " << s.name << endl;
            cout << "Enter new name: ";
            cin.getline(s.name, 50);
            cout << "Current course: " << s.course << endl;
            cout << "Enter new course: ";
            cin.getline(s.course, 30);

            // go back one record and overwrite it
            file.seekp(-(long)sizeof(s), ios::cur);
            file.write((char*)&s, sizeof(s));
            cout << "Record updated successfully.\n";
            break;
        }
    }
    file.close();

    if (!found) cout << "Student not found.\n";
}

void deleteStudent() {
    int roll;
    cout << "\n--- Delete Student ---\n";
    cout << "Enter roll number to delete: ";
    cin >> roll;

    ifstream fin(FILENAME, ios::binary);
    ofstream fout("temp.dat", ios::binary);
    Student s;
    bool found = false;

    while (fin.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) found = true;
        else fout.write((char*)&s, sizeof(s));
    }
    fin.close();
    fout.close();

    remove(FILENAME);
    rename("temp.dat", FILENAME);

    if (found) cout << "Record deleted.\n";
    else cout << "Student not found.\n";
}

// ---------- Module 2: Search and display ----------

void showStudent(Student s) {
    printLine();
    cout << "Roll No    : " << s.roll << endl;
    cout << "Name       : " << s.name << endl;
    cout << "Course     : " << s.course << endl;
    if (s.marksEntered) {
        cout << "Total      : " << s.total << " / " << SUBJECTS * 100 << endl;
        cout << "Percentage : " << fixed << setprecision(2) << s.percentage << "%" << endl;
        cout << "Grade      : " << s.grade << endl;
    } else {
        cout << "Marks      : Not entered yet\n";
    }
    printLine();
}

void searchByRoll() {
    int roll;
    cout << "\nEnter roll number to search: ";
    cin >> roll;

    ifstream fin(FILENAME, ios::binary);
    Student s;
    bool found = false;

    while (fin.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            showStudent(s);
            found = true;
            break;
        }
    }
    fin.close();

    if (!found) cout << "Student not found.\n";
}

void searchByName() {
    char key[50];
    cin.ignore();
    cout << "\nEnter name to search: ";
    cin.getline(key, 50);

    ifstream fin(FILENAME, ios::binary);
    Student s;
    bool found = false;

    while (fin.read((char*)&s, sizeof(s))) {
        // strstr checks if key is part of the name (case sensitive)
        if (strstr(s.name, key) != NULL) {
            showStudent(s);
            found = true;
        }
    }
    fin.close();

    if (!found) cout << "No student found with this name.\n";
}

void displayAll() {
    ifstream fin(FILENAME, ios::binary);
    Student s;
    int count = 0;

    cout << "\n--- All Students ---\n";
    cout << left << setw(8) << "Roll" << setw(22) << "Name"
         << setw(15) << "Course" << setw(8) << "Grade" << endl;
    printLine();

    while (fin.read((char*)&s, sizeof(s))) {
        cout << left << setw(8) << s.roll << setw(22) << s.name
             << setw(15) << s.course << setw(8) << s.grade << endl;
        count++;
    }
    fin.close();

    if (count == 0) cout << "No records found.\n";
    else cout << "\nTotal students: " << count << endl;
}

// ---------- Module 3: Marks and grades ----------

void enterMarks() {
    int roll;
    cout << "\n--- Enter Marks ---\n";
    cout << "Enter roll number: ";
    cin >> roll;

    fstream file(FILENAME, ios::binary | ios::in | ios::out);
    Student s;
    bool found = false;

    while (file.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            found = true;
            cout << "Student: " << s.name << endl;

            s.total = 0;
            for (int i = 0; i < SUBJECTS; i++) {
                do {
                    cout << "Marks in " << subjectNames[i] << " (out of 100): ";
                    cin >> s.marks[i];
                    if (s.marks[i] < 0 || s.marks[i] > 100)
                        cout << "Invalid marks, enter between 0 and 100.\n";
                } while (s.marks[i] < 0 || s.marks[i] > 100);
                s.total += s.marks[i];
            }

            s.percentage = s.total / SUBJECTS;
            findGrade(s.percentage, s.grade);
            s.marksEntered = 1;

            file.seekp(-(long)sizeof(s), ios::cur);
            file.write((char*)&s, sizeof(s));

            cout << "\nMarks saved. Percentage = " << fixed << setprecision(2)
                 << s.percentage << "%, Grade = " << s.grade << endl;
            break;
        }
    }
    file.close();

    if (!found) cout << "Student not found.\n";
}

// ---------- Module 4: Reports ----------

void printReport(Student s) {
    cout << "\n============================================================\n";
    cout << "                    STUDENT RESULT REPORT\n";
    cout << "============================================================\n";
    cout << "Roll No : " << s.roll << endl;
    cout << "Name    : " << s.name << endl;
    cout << "Course  : " << s.course << endl;
    printLine();
    cout << left << setw(20) << "Subject" << setw(10) << "Marks" << endl;
    printLine();

    for (int i = 0; i < SUBJECTS; i++) {
        cout << left << setw(20) << subjectNames[i] << setw(10) << s.marks[i] << endl;
    }

    printLine();
    cout << "Total      : " << s.total << " / " << SUBJECTS * 100 << endl;
    cout << "Percentage : " << fixed << setprecision(2) << s.percentage << "%" << endl;
    cout << "Grade      : " << s.grade << endl;
    if (strcmp(s.grade, "F") == 0) cout << "Result     : FAIL\n";
    else cout << "Result     : PASS\n";
    cout << "============================================================\n";
}

void singleReport() {
    int roll;
    cout << "\nEnter roll number: ";
    cin >> roll;

    ifstream fin(FILENAME, ios::binary);
    Student s;
    bool found = false;

    while (fin.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            found = true;
            if (s.marksEntered) printReport(s);
            else cout << "Marks not entered for this student yet.\n";
            break;
        }
    }
    fin.close();

    if (!found) cout << "Student not found.\n";
}

void classReport() {
    ifstream fin(FILENAME, ios::binary);
    Student s;
    int count = 0, passed = 0;
    float highest = -1;
    char topper[50] = "";

    cout << "\n--- Class Result Summary ---\n";
    cout << left << setw(8) << "Roll" << setw(22) << "Name"
         << setw(10) << "Total" << setw(10) << "Percent" << setw(8) << "Grade" << endl;
    printLine();

    while (fin.read((char*)&s, sizeof(s))) {
        if (!s.marksEntered) continue;
        cout << left << setw(8) << s.roll << setw(22) << s.name
             << setw(10) << s.total << setw(10) << fixed << setprecision(2)
             << s.percentage << setw(8) << s.grade << endl;
        count++;
        if (strcmp(s.grade, "F") != 0) passed++;
        if (s.percentage > highest) {
            highest = s.percentage;
            strcpy(topper, s.name);
        }
    }
    fin.close();

    if (count == 0) {
        cout << "No results available.\n";
        return;
    }

    printLine();
    cout << "Students with result : " << count << endl;
    cout << "Passed               : " << passed << endl;
    cout << "Failed               : " << count - passed << endl;
    cout << "Topper               : " << topper << " (" << highest << "%)\n";
}

// ---------- main ----------

int main() {
    int choice;

    do {
        cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add student\n";
        cout << "2. Update student\n";
        cout << "3. Delete student\n";
        cout << "4. Search by roll number\n";
        cout << "5. Search by name\n";
        cout << "6. Display all students\n";
        cout << "7. Enter marks\n";
        cout << "8. Student result report\n";
        cout << "9. Class result summary\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: searchByRoll(); break;
            case 5: searchByName(); break;
            case 6: displayAll(); break;
            case 7: enterMarks(); break;
            case 8: singleReport(); break;
            case 9: classReport(); break;
            case 0: cout << "Thank you!\n"; break;
            default: cout << "Wrong choice, try again.\n";
        }
    } while (choice != 0);

    return 0;
}
