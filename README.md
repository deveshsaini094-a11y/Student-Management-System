# Student Management System

A console-based Student Management System written in C++. It stores student records in a file, so the data is saved even after the program is closed.

## Features

- Add, update and delete student records
- Search students by roll number or name
- Display all students in a table
- Enter marks for 5 subjects and calculate total, percentage and grade
- Generate a result report for a single student
- Generate a class result summary (passed, failed, topper)

## Modules

| Module | Description | Functions |
|---|---|---|
| Module 1 | Add and update student records | `addStudent()`, `updateStudent()`, `deleteStudent()`, `rollExists()` |
| Module 2 | Search and display student details | `showStudent()`, `searchByRoll()`, `searchByName()`, `displayAll()` |
| Module 3 | Enter marks and calculate grades | `enterMarks()`, `findGrade()` |
| Module 4 | Generate student result reports | `printReport()`, `singleReport()`, `classReport()` |

## Team Members

| Name | Module |
|---|---|
| Devesh Saini | Module 1: Add and update student records |
| Dhanraj Mehra | Module 2: Search and display student details |
| Dhirendra pratap singh| Module 3: Enter marks and calculate grades |
| Dhruv khadunkar | Module 4: Generate student result reports |

## Technologies Used

- Language: C++
- Concepts: structures, functions, file handling (binary files), arrays, loops, switch-case
- Header files: `iostream`, `fstream`, `cstring`, `iomanip`

## How to Run

1. Make sure a C++ compiler (g++) is installed.
2. Open a terminal in the project folder.
3. Compile the program:
   ```
   g++ student_management.cpp -o student
   ```
4. Run it:
   ```
   ./student
   ```
   On Windows, use `student.exe` instead.

You can also open `student_management.cpp` in Code::Blocks or Dev-C++ and run it from there.

## Menu Options

```
1. Add student
2. Update student
3. Delete student
4. Search by roll number
5. Search by name
6. Display all students
7. Enter marks
8. Student result report
9. Class result summary
0. Exit
```

## Grading System

| Percentage | Grade |
|---|---|
| 90 and above | A+ |
| 80 - 89 | A |
| 70 - 79 | B |
| 60 - 69 | C |
| 50 - 59 | D |
| 40 - 49 | E |
| Below 40 | F (Fail) |

Subjects: Maths, Physics, Chemistry, English, Computer (100 marks each).

## Sample Output

```
============================================================
                    STUDENT RESULT REPORT
============================================================
Roll No : 101
Name    : Rahul Sharma
Course  : BCA
------------------------------------------------------------
Subject             Marks
------------------------------------------------------------
Maths               80.00
Physics             75.00
Chemistry           90.00
English             85.00
Computer            70.00
------------------------------------------------------------
Total      : 400.00 / 500
Percentage : 80.00%
Grade      : A
Result     : PASS
============================================================
```

## File Structure

```
.
├── student_management.cpp   # main source code
├── students.dat             # created automatically to store records
└── README.md
```

## Limitations

- Name search is case sensitive.
- Data is stored in a binary file, so it cannot be opened in a text editor.
- Subjects and their count are fixed in the code.

## Future Improvements

- Add login for admin and teachers
- Make name search case insensitive
- Add attendance tracking
- Add a graphical interface
