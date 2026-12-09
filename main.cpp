#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

// Maximum capacities using standard arrays
const int MAX_STUDENTS = 100;
const int MAX_SUBJECTS = 20;
const int MAX_QUESTIONS = 200;
const int MAX_RESULTS = 200;

// File names for persistent storage
const string STUDENTS_FILE = "students.txt";
const string SUBJECTS_FILE = "subjects.txt";
const string QUESTIONS_FILE = "questions.txt";
const string RESULTS_FILE = "results.txt";

// Structure for Student details
struct Student {
    string studentId;
    string name;
    string department;
    int year;
};

// Structure for Subject details
struct Subject {
    string subjectCode;
    string subjectName;
};

// Structure for Multiple-Choice Question
struct Question {
    string subjectCode;
    string questionText;
    string options[4];
    char correctOption; // 'A', 'B', 'C', or 'D'
};

// Structure for Examination Result
struct Result {
    string studentId;
    string studentName;
    string department;
    int year;
    string subjectCode;
    string subjectName;
    int totalQuestions;
    int marksObtained;
    double percentage;
    string grade;
    string status; // "Pass" or "Fail"
};

// Helper function to clear invalid input from cin
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Helper function to get a validated integer within a range
int getValidatedInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            clearInputBuffer();
            return value;
        }
        cout << "Invalid input! Please enter a number between " << minVal << " and " << maxVal << ".\n";
        clearInputBuffer();
    }
}

// Helper function to get a non-empty string
string getNonEmptyString(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        if (!input.empty()) {
            return input;
        }
        cout << "Input cannot be empty. Please try again.\n";
    }
}

// Helper function to get a valid MCQ option (A, B, C, or D)
char getValidatedOption(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        if (input.length() == 1) {
            char ch = toupper(input[0]);
            if (ch == 'A' || ch == 'B' || ch == 'C' || ch == 'D') {
                return ch;
            }
        }
        cout << "Invalid option! Please enter A, B, C, or D.\n";
    }
}

// Helper function to convert string to uppercase
string toUpperCase(string str) {
    for (size_t i = 0; i < str.length(); i++) {
        str[i] = toupper(str[i]);
    }
    return str;
}

// Helper function to split a pipe-delimited line into fields
int splitLine(const string& line, string fields[], int maxFields) {
    int count = 0;
    string current = "";
    for (size_t i = 0; i < line.length(); i++) {
        if (line[i] == '|') {
            if (count < maxFields) {
                fields[count++] = current;
            }
            current = "";
        } else {
            current += line[i];
        }
    }
    if (count < maxFields) {
        fields[count++] = current;
    }
    return count;
}

// Main Class encapsulating the Digital Examination and Result Processing System
class ExamSystem {
private:
    Student students[MAX_STUDENTS];
    int studentCount;

    Subject subjects[MAX_SUBJECTS];
    int subjectCount;

    Question questions[MAX_QUESTIONS];
    int questionCount;

    Result results[MAX_RESULTS];
    int resultCount;

    // Calculate grade based on percentage
    string calculateGrade(double percentage) {
        if (percentage >= 90.0) return "A+";
        else if (percentage >= 80.0) return "A";
        else if (percentage >= 70.0) return "B";
        else if (percentage >= 60.0) return "C";
        else if (percentage >= 40.0) return "D";
        else return "F";
    }

    // Find student index by ID (-1 if not found)
    int findStudentIndex(const string& id) {
        for (int i = 0; i < studentCount; i++) {
            if (toUpperCase(students[i].studentId) == toUpperCase(id)) {
                return i;
            }
        }
        return -1;
    }

    // Find subject index by Code (-1 if not found)
    int findSubjectIndex(const string& code) {
        for (int i = 0; i < subjectCount; i++) {
            if (toUpperCase(subjects[i].subjectCode) == toUpperCase(code)) {
                return i;
            }
        }
        return -1;
    }

    // Save all students to file
    void saveStudents() {
        ofstream outFile(STUDENTS_FILE.c_str());
        if (!outFile) {
            cout << "Error: Could not open " << STUDENTS_FILE << " for writing.\n";
            return;
        }
        for (int i = 0; i < studentCount; i++) {
            outFile << students[i].studentId << "|"
                    << students[i].name << "|"
                    << students[i].department << "|"
                    << students[i].year << "\n";
        }
        outFile.close();
    }

    // Load all students from file
    void loadStudents() {
        ifstream inFile(STUDENTS_FILE.c_str());
        if (!inFile) return;

        studentCount = 0;
        string line;
        string fields[4];
        while (getline(inFile, line) && studentCount < MAX_STUDENTS) {
            if (line.empty()) continue;
            if (splitLine(line, fields, 4) == 4) {
                students[studentCount].studentId = fields[0];
                students[studentCount].name = fields[1];
                students[studentCount].department = fields[2];
                students[studentCount].year = stoi(fields[3]);
                studentCount++;
            }
        }
        inFile.close();
    }

    // Save all subjects to file
    void saveSubjects() {
        ofstream outFile(SUBJECTS_FILE.c_str());
        if (!outFile) {
            cout << "Error: Could not open " << SUBJECTS_FILE << " for writing.\n";
            return;
        }
        for (int i = 0; i < subjectCount; i++) {
            outFile << subjects[i].subjectCode << "|"
                    << subjects[i].subjectName << "\n";
        }
        outFile.close();
    }

    // Load all subjects from file
    void loadSubjects() {
        ifstream inFile(SUBJECTS_FILE.c_str());
        if (!inFile) return;

        subjectCount = 0;
        string line;
        string fields[2];
        while (getline(inFile, line) && subjectCount < MAX_SUBJECTS) {
            if (line.empty()) continue;
            if (splitLine(line, fields, 2) == 2) {
                subjects[subjectCount].subjectCode = fields[0];
                subjects[subjectCount].subjectName = fields[1];
                subjectCount++;
            }
        }
        inFile.close();
    }

    // Save all questions to file
    void saveQuestions() {
        ofstream outFile(QUESTIONS_FILE.c_str());
        if (!outFile) {
            cout << "Error: Could not open " << QUESTIONS_FILE << " for writing.\n";
            return;
        }
        for (int i = 0; i < questionCount; i++) {
            outFile << questions[i].subjectCode << "|"
                    << questions[i].questionText << "|"
                    << questions[i].options[0] << "|"
                    << questions[i].options[1] << "|"
                    << questions[i].options[2] << "|"
                    << questions[i].options[3] << "|"
                    << questions[i].correctOption << "\n";
        }
        outFile.close();
    }

    // Load all questions from file
    void loadQuestions() {
        ifstream inFile(QUESTIONS_FILE.c_str());
        if (!inFile) return;

        questionCount = 0;
        string line;
        string fields[7];
        while (getline(inFile, line) && questionCount < MAX_QUESTIONS) {
            if (line.empty()) continue;
            if (splitLine(line, fields, 7) == 7) {
                questions[questionCount].subjectCode = fields[0];
                questions[questionCount].questionText = fields[1];
                questions[questionCount].options[0] = fields[2];
                questions[questionCount].options[1] = fields[3];
                questions[questionCount].options[2] = fields[4];
                questions[questionCount].options[3] = fields[5];
                questions[questionCount].correctOption = fields[6][0];
                questionCount++;
            }
        }
        inFile.close();
    }

    // Save all results to file
    void saveResults() {
        ofstream outFile(RESULTS_FILE.c_str());
        if (!outFile) {
            cout << "Error: Could not open " << RESULTS_FILE << " for writing.\n";
            return;
        }
        for (int i = 0; i < resultCount; i++) {
            outFile << results[i].studentId << "|"
                    << results[i].studentName << "|"
                    << results[i].department << "|"
                    << results[i].year << "|"
                    << results[i].subjectCode << "|"
                    << results[i].subjectName << "|"
                    << results[i].totalQuestions << "|"
                    << results[i].marksObtained << "|"
                    << fixed << setprecision(2) << results[i].percentage << "|"
                    << results[i].grade << "|"
                    << results[i].status << "\n";
        }
        outFile.close();
    }

    // Load all results from file
    void loadResults() {
        ifstream inFile(RESULTS_FILE.c_str());
        if (!inFile) return;

        resultCount = 0;
        string line;
        string fields[11];
        while (getline(inFile, line) && resultCount < MAX_RESULTS) {
            if (line.empty()) continue;
            if (splitLine(line, fields, 11) == 11) {
                results[resultCount].studentId = fields[0];
                results[resultCount].studentName = fields[1];
                results[resultCount].department = fields[2];
                results[resultCount].year = stoi(fields[3]);
                results[resultCount].subjectCode = fields[4];
                results[resultCount].subjectName = fields[5];
                results[resultCount].totalQuestions = stoi(fields[6]);
                results[resultCount].marksObtained = stoi(fields[7]);
                results[resultCount].percentage = stod(fields[8]);
                results[resultCount].grade = fields[9];
                results[resultCount].status = fields[10];
                resultCount++;
            }
        }
        inFile.close();
    }

public:
    // Constructor: initialize counts and load existing data from files
    ExamSystem() {
        studentCount = 0;
        subjectCount = 0;
        questionCount = 0;
        resultCount = 0;
        loadStudents();
        loadSubjects();
        loadQuestions();
        loadResults();
    }

    // ================= STUDENT MANAGEMENT =================
    void addStudent() {
        if (studentCount >= MAX_STUDENTS) {
            cout << "Student database is full!\n";
            return;
        }
        cout << "\n--- Add New Student ---\n";
        string id = getNonEmptyString("Enter Student ID: ");
        if (findStudentIndex(id) != -1) {
            cout << "Error: A student with ID '" << id << "' already exists.\n";
            return;
        }

        students[studentCount].studentId = id;
        students[studentCount].name = getNonEmptyString("Enter Student Name: ");
        students[studentCount].department = getNonEmptyString("Enter Department (e.g., CSE, ECE, IT): ");
        students[studentCount].year = getValidatedInt("Enter Year (1-4): ", 1, 4);

        studentCount++;
        saveStudents();
        cout << "Student added successfully!\n";
    }

    void displayAllStudents() {
        cout << "\n--- All Student Records ---\n";
        if (studentCount == 0) {
            cout << "No student records found.\n";
            return;
        }
        cout << left << setw(12) << "Student ID"
             << setw(25) << "Name"
             << setw(15) << "Department"
             << setw(6) << "Year" << "\n";
        cout << string(58, '-') << "\n";
        for (int i = 0; i < studentCount; i++) {
            cout << left << setw(12) << students[i].studentId
                 << setw(25) << students[i].name
                 << setw(15) << students[i].department
                 << setw(6) << students[i].year << "\n";
        }
    }

    void searchStudent() {
        cout << "\n--- Search Student ---\n";
        string id = getNonEmptyString("Enter Student ID to search: ");
        int idx = findStudentIndex(id);
        if (idx == -1) {
            cout << "Student with ID '" << id << "' not found.\n";
            return;
        }
        cout << "\nStudent Found:\n";
        cout << "Student ID : " << students[idx].studentId << "\n";
        cout << "Name       : " << students[idx].name << "\n";
        cout << "Department : " << students[idx].department << "\n";
        cout << "Year       : " << students[idx].year << "\n";
    }

    void updateStudent() {
        cout << "\n--- Update Student Record ---\n";
        string id = getNonEmptyString("Enter Student ID to update: ");
        int idx = findStudentIndex(id);
        if (idx == -1) {
            cout << "Student with ID '" << id << "' not found.\n";
            return;
        }
        cout << "Updating details for " << students[idx].name << ":\n";
        students[idx].name = getNonEmptyString("Enter New Name: ");
        students[idx].department = getNonEmptyString("Enter New Department: ");
        students[idx].year = getValidatedInt("Enter New Year (1-4): ", 1, 4);

        saveStudents();
        cout << "Student record updated successfully!\n";
    }

    void deleteStudent() {
        cout << "\n--- Delete Student Record ---\n";
        string id = getNonEmptyString("Enter Student ID to delete: ");
        int idx = findStudentIndex(id);
        if (idx == -1) {
            cout << "Student with ID '" << id << "' not found.\n";
            return;
        }
        for (int i = idx; i < studentCount - 1; i++) {
            students[i] = students[i + 1];
        }
        studentCount--;
        saveStudents();
        cout << "Student record deleted successfully!\n";
    }

    // ================= EXAMINATION MANAGEMENT =================
    void addSubject() {
        if (subjectCount >= MAX_SUBJECTS) {
            cout << "Subject limit reached!\n";
            return;
        }
        cout << "\n--- Add New Subject ---\n";
        string code = toUpperCase(getNonEmptyString("Enter Subject Code (e.g., CS101): "));
        if (findSubjectIndex(code) != -1) {
            cout << "Error: Subject with code '" << code << "' already exists.\n";
            return;
        }
        subjects[subjectCount].subjectCode = code;
        subjects[subjectCount].subjectName = getNonEmptyString("Enter Subject Name: ");
        subjectCount++;
        saveSubjects();
        cout << "Subject added successfully!\n";
    }

    void addQuestion() {
        if (questionCount >= MAX_QUESTIONS) {
            cout << "Question bank is full!\n";
            return;
        }
        if (subjectCount == 0) {
            cout << "No subjects available. Please add a subject first.\n";
            return;
        }
        cout << "\n--- Add Examination Question ---\n";
        cout << "Available Subjects:\n";
        for (int i = 0; i < subjectCount; i++) {
            cout << "  " << subjects[i].subjectCode << " - " << subjects[i].subjectName << "\n";
        }

        string code = toUpperCase(getNonEmptyString("Enter Subject Code: "));
        if (findSubjectIndex(code) == -1) {
            cout << "Error: Subject code '" << code << "' not found.\n";
            return;
        }

        questions[questionCount].subjectCode = code;
        questions[questionCount].questionText = getNonEmptyString("Enter Question Text: ");
        questions[questionCount].options[0] = getNonEmptyString("Enter Option A: ");
        questions[questionCount].options[1] = getNonEmptyString("Enter Option B: ");
        questions[questionCount].options[2] = getNonEmptyString("Enter Option C: ");
        questions[questionCount].options[3] = getNonEmptyString("Enter Option D: ");
        questions[questionCount].correctOption = getValidatedOption("Enter Correct Option (A/B/C/D): ");

        questionCount++;
        saveQuestions();
        cout << "Question added successfully!\n";
    }

    void viewSubjectsAndQuestions() {
        cout << "\n--- Subjects & Question Counts ---\n";
        if (subjectCount == 0) {
            cout << "No subjects found.\n";
            return;
        }
        for (int i = 0; i < subjectCount; i++) {
            int qCount = 0;
            for (int j = 0; j < questionCount; j++) {
                if (questions[j].subjectCode == subjects[i].subjectCode) {
                    qCount++;
                }
            }
            cout << i + 1 << ". [" << subjects[i].subjectCode << "] "
                 << subjects[i].subjectName << " (" << qCount << " questions)\n";
        }
    }

    // ================= RESULT PROCESSING & ADMIN REPORTS =================
    void viewAllResults() {
        cout << "\n--- All Student Examination Results ---\n";
        if (resultCount == 0) {
            cout << "No examination results recorded yet.\n";
            return;
        }
        cout << left << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(10) << "Subject"
             << setw(10) << "Marks"
             << setw(10) << "Percent"
             << setw(8) << "Grade"
             << setw(8) << "Status" << "\n";
        cout << string(76, '-') << "\n";

        for (int i = 0; i < resultCount; i++) {
            string marksStr = to_string(results[i].marksObtained) + "/" + to_string(results[i].totalQuestions);
            cout << left << setw(10) << results[i].studentId
                 << setw(20) << results[i].studentName
                 << setw(10) << results[i].subjectCode
                 << setw(10) << marksStr
                 << fixed << setprecision(2) << setw(10) << results[i].percentage
                 << setw(8) << results[i].grade
                 << setw(8) << results[i].status << "\n";
        }
    }

    void displayClassWisePerformance() {
        cout << "\n--- Class-Wise Performance Report ---\n";
        if (resultCount == 0) {
            cout << "No examination results available to generate class-wise performance.\n";
            return;
        }

        // Collect unique Department + Year combinations
        string classDepts[MAX_RESULTS];
        int classYears[MAX_RESULTS];
        int classCount = 0;

        for (int i = 0; i < resultCount; i++) {
            bool exists = false;
            for (int j = 0; j < classCount; j++) {
                if (toUpperCase(classDepts[j]) == toUpperCase(results[i].department) &&
                    classYears[j] == results[i].year) {
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                classDepts[classCount] = results[i].department;
                classYears[classCount] = results[i].year;
                classCount++;
            }
        }

        cout << left << setw(15) << "Department"
             << setw(8) << "Year"
             << setw(10) << "Exams"
             << setw(12) << "Avg (%)"
             << setw(12) << "Highest (%)"
             << setw(10) << "Passed" << "\n";
        cout << string(67, '-') << "\n";

        for (int c = 0; c < classCount; c++) {
            int exams = 0;
            int passed = 0;
            double totalPct = 0.0;
            double highestPct = 0.0;

            for (int i = 0; i < resultCount; i++) {
                if (toUpperCase(results[i].department) == toUpperCase(classDepts[c]) &&
                    results[i].year == classYears[c]) {
                    exams++;
                    totalPct += results[i].percentage;
                    if (results[i].percentage > highestPct) {
                        highestPct = results[i].percentage;
                    }
                    if (results[i].status == "Pass") {
                        passed++;
                    }
                }
            }
            double avgPct = (exams > 0) ? (totalPct / exams) : 0.0;
            cout << left << setw(15) << classDepts[c]
                 << setw(8) << classYears[c]
                 << setw(10) << exams
                 << fixed << setprecision(2) << setw(12) << avgPct
                 << fixed << setprecision(2) << setw(12) << highestPct
                 << setw(10) << passed << "\n";
        }
    }

    // ================= STUDENT MODULE =================
    void attendExamination(int studentIdx) {
        if (subjectCount == 0) {
            cout << "No subjects available for examination.\n";
            return;
        }

        cout << "\n--- Available Examinations ---\n";
        for (int i = 0; i < subjectCount; i++) {
            cout << i + 1 << ". [" << subjects[i].subjectCode << "] " << subjects[i].subjectName << "\n";
        }
        int choice = getValidatedInt("Select a subject number (0 to cancel): ", 0, subjectCount);
        if (choice == 0) return;

        Subject selectedSub = subjects[choice - 1];

        // Gather questions for the selected subject
        int subQuestionIndices[MAX_QUESTIONS];
        int subQCount = 0;
        for (int i = 0; i < questionCount; i++) {
            if (questions[i].subjectCode == selectedSub.subjectCode) {
                subQuestionIndices[subQCount++] = i;
            }
        }

        if (subQCount == 0) {
            cout << "No questions have been added for " << selectedSub.subjectName << " yet.\n";
            return;
        }

        cout << "\n========================================\n";
        cout << "  EXAMINATION: " << selectedSub.subjectName << " (" << selectedSub.subjectCode << ")\n";
        cout << "  Total Questions: " << subQCount << "\n";
        cout << "========================================\n";

        int marks = 0;
        for (int i = 0; i < subQCount; i++) {
            Question q = questions[subQuestionIndices[i]];
            cout << "\nQ" << (i + 1) << ": " << q.questionText << "\n";
            cout << "  A) " << q.options[0] << "\n";
            cout << "  B) " << q.options[1] << "\n";
            cout << "  C) " << q.options[2] << "\n";
            cout << "  D) " << q.options[3] << "\n";

            char ans = getValidatedOption("Your Answer (A/B/C/D): ");
            if (ans == q.correctOption) {
                marks++;
            }
        }

        double percentage = (static_cast<double>(marks) / subQCount) * 100.0;
        string grade = calculateGrade(percentage);
        string status = (percentage >= 40.0) ? "Pass" : "Fail";

        // Save result
        if (resultCount < MAX_RESULTS) {
            results[resultCount].studentId = students[studentIdx].studentId;
            results[resultCount].studentName = students[studentIdx].name;
            results[resultCount].department = students[studentIdx].department;
            results[resultCount].year = students[studentIdx].year;
            results[resultCount].subjectCode = selectedSub.subjectCode;
            results[resultCount].subjectName = selectedSub.subjectName;
            results[resultCount].totalQuestions = subQCount;
            results[resultCount].marksObtained = marks;
            results[resultCount].percentage = percentage;
            results[resultCount].grade = grade;
            results[resultCount].status = status;
            resultCount++;
            saveResults();
        }

        // Display immediate result report
        cout << "\n========================================\n";
        cout << "          EXAMINATION SUBMITTED         \n";
        cout << "========================================\n";
        cout << "Student Name   : " << students[studentIdx].name << " (" << students[studentIdx].studentId << ")\n";
        cout << "Subject        : " << selectedSub.subjectName << "\n";
        cout << "Marks Obtained : " << marks << " / " << subQCount << "\n";
        cout << "Percentage     : " << fixed << setprecision(2) << percentage << "%\n";
        cout << "Grade          : " << grade << "\n";
        cout << "Status         : " << status << "\n";
        cout << "========================================\n";
    }

    void viewStudentResults(int studentIdx) {
        cout << "\n--- Individual Result Report ---\n";
        cout << "Student ID : " << students[studentIdx].studentId << "\n";
        cout << "Name       : " << students[studentIdx].name << "\n";
        cout << "Department : " << students[studentIdx].department << " (Year " << students[studentIdx].year << ")\n";
        cout << string(65, '-') << "\n";

        bool found = false;
        cout << left << setw(10) << "Code"
             << setw(22) << "Subject"
             << setw(10) << "Marks"
             << setw(10) << "Percent"
             << setw(7) << "Grade"
             << setw(8) << "Status" << "\n";
        cout << string(65, '-') << "\n";

        for (int i = 0; i < resultCount; i++) {
            if (toUpperCase(results[i].studentId) == toUpperCase(students[studentIdx].studentId)) {
                found = true;
                string marksStr = to_string(results[i].marksObtained) + "/" + to_string(results[i].totalQuestions);
                cout << left << setw(10) << results[i].subjectCode
                     << setw(22) << results[i].subjectName
                     << setw(10) << marksStr
                     << fixed << setprecision(2) << setw(10) << results[i].percentage
                     << setw(7) << results[i].grade
                     << setw(8) << results[i].status << "\n";
            }
        }
        if (!found) {
            cout << "No examination results found for this student.\n";
        }
    }

    // ================= MENUS =================
    void adminMenu() {
        int choice;
        do {
            cout << "\n========================================\n";
            cout << "              ADMIN MODULE              \n";
            cout << "========================================\n";
            cout << "1. Add Student\n";
            cout << "2. Display All Students\n";
            cout << "3. Search Student by ID\n";
            cout << "4. Update Student Record\n";
            cout << "5. Delete Student Record\n";
            cout << "6. Add Subject\n";
            cout << "7. Add Examination Question\n";
            cout << "8. View Subjects & Question Counts\n";
            cout << "9. View All Student Results\n";
            cout << "10. Display Class-Wise Performance\n";
            cout << "0. Back to Main Menu\n";
            cout << "========================================\n";
            choice = getValidatedInt("Enter your choice: ", 0, 10);

            switch (choice) {
                case 1: addStudent(); break;
                case 2: displayAllStudents(); break;
                case 3: searchStudent(); break;
                case 4: updateStudent(); break;
                case 5: deleteStudent(); break;
                case 6: addSubject(); break;
                case 7: addQuestion(); break;
                case 8: viewSubjectsAndQuestions(); break;
                case 9: viewAllResults(); break;
                case 10: displayClassWisePerformance(); break;
                case 0: cout << "Returning to Main Menu...\n"; break;
            }
        } while (choice != 0);
    }

    void studentMenu() {
        cout << "\n--- Student Portal Login ---\n";
        string id = getNonEmptyString("Enter your Student ID: ");
        int idx = findStudentIndex(id);
        if (idx == -1) {
            cout << "Error: Student ID '" << id << "' not found. Please contact Admin.\n";
            return;
        }

        int choice;
        do {
            cout << "\n========================================\n";
            cout << "   WELCOME, " << students[idx].name << " (" << students[idx].studentId << ")\n";
            cout << "========================================\n";
            cout << "1. Attend Examination\n";
            cout << "2. View My Examination Results\n";
            cout << "0. Logout to Main Menu\n";
            cout << "========================================\n";
            choice = getValidatedInt("Enter your choice: ", 0, 2);

            switch (choice) {
                case 1: attendExamination(idx); break;
                case 2: viewStudentResults(idx); break;
                case 0: cout << "Logging out...\n"; break;
            }
        } while (choice != 0);
    }

    void run() {
        int choice;
        do {
            cout << "\n================================================\n";
            cout << "  DIGITAL EXAMINATION & RESULT PROCESSING SYSTEM\n";
            cout << "================================================\n";
            cout << "1. Admin Module\n";
            cout << "2. Student Module\n";
            cout << "0. Exit\n";
            cout << "================================================\n";
            choice = getValidatedInt("Enter your choice: ", 0, 2);

            switch (choice) {
                case 1: adminMenu(); break;
                case 2: studentMenu(); break;
                case 0: cout << "Thank you for using the system. Goodbye!\n"; break;
            }
        } while (choice != 0);
    }
};

int main() {
    ExamSystem system;
    system.run();
    return 0;
}
