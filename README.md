# Digital Examination and Result Processing System

A menu-driven console application written in **C++** for managing students, conducting multiple-choice examinations, and processing results automatically with persistent file storage.

## Features

### 1. Student Management
- Add student details (Student ID, Name, Department, Year).
- Display all registered student records.
- Search for a student by Student ID.
- Update and delete existing student records.

### 2. Examination Management
- Create examinations for different subjects.
- Add multiple-choice questions with four options (A, B, C, D) and a correct answer.
- View available subjects and their question counts.
- Conduct interactive MCQ examinations and calculate marks automatically.

### 3. Result Processing
- Automatically calculate total marks obtained and percentage.
- Assign grades (`A+`, `A`, `B`, `C`, `D`, `F`) based on percentage.
- Determine `Pass` (>= 40%) or `Fail` (< 40%) status.
- Generate individual student result reports and class-wise performance summaries.

### 4. Admin Module
- Full student record management (Add, View, Search, Update, Delete).
- Subject and question bank management.
- View all student examination results.
- Display class-wise performance (Department & Year breakdown with average, highest percentage, and pass count).

### 5. Student Module
- Login using Student ID.
- Attend available subject examinations.
- Submit answers and view immediate results.
- Check personal examination history (marks, percentage, grade, status).

## Technologies Used
- **Language:** C++ (Standard C++11 or later)
- **Concepts:** Classes & Objects, Structures, Arrays, Functions, Conditional Statements, Loops, Switch Statements, File Handling (`fstream`), Input Validation.
- **Storage:** Plain-text files (`students.txt`, `subjects.txt`, `questions.txt`, `results.txt`).

## Execution Instructions

### Compile
Using `g++`:
```bash
g++ -std=c++11 main.cpp -o exam_system
```

### Run
On Windows:
```bash
exam_system.exe
```
On Linux / macOS:
```bash
./exam_system
```

## Sample Input and Output

```text
================================================
  DIGITAL EXAMINATION & RESULT PROCESSING SYSTEM
================================================
1. Admin Module
2. Student Module
0. Exit
================================================
Enter your choice: 1

========================================
              ADMIN MODULE              
========================================
1. Add Student
...
Enter your choice: 1

--- Add New Student ---
Enter Student ID: S101
Enter Student Name: Alice Johnson
Enter Department (e.g., CSE, ECE, IT): CSE
Enter Year (1-4): 2
Student added successfully!
```

### Student Taking an Exam
```text
--- Student Portal Login ---
Enter your Student ID: S101

========================================
   WELCOME, Alice Johnson (S101)
========================================
1. Attend Examination
2. View My Examination Results
0. Logout to Main Menu
========================================
Enter your choice: 1

--- Available Examinations ---
1. [CS101] C++ Programming
Select a subject number (0 to cancel): 1

========================================
  EXAMINATION: C++ Programming (CS101)
  Total Questions: 1
========================================

Q1: Which keyword is used to define a class in C++?
  A) struct
  B) class
  C) object
  D) define
Your Answer (A/B/C/D): B

========================================
          EXAMINATION SUBMITTED         
========================================
Student Name   : Alice Johnson (S101)
Subject        : C++ Programming
Marks Obtained : 1 / 1
Percentage     : 100.00%
Grade          : A+
Status         : Pass
========================================
```
