
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Student {
    int id{};
    string name;
    string course;
    float marks{};
};

class StudentManagementSystem {
private:
    vector<Student> students;
    const string filename = "students.txt";

    // Read a valid integer
    int readInt(const string& prompt) const {
        string line;

        while (true) {
            cout << prompt;
            if (!getline(cin, line)) return 0;

            stringstream input(line);
            int value;
            char extra;

            if ((input >> value) && !(input >> extra))
                return value;

            cout << "Invalid input. Enter a whole number.\n";
        }
    }

    // Read marks between 0 and 100
    float readMarks() const {
        string line;

        while (true) {
            cout << "Enter marks (0-100): ";
            if (!getline(cin, line)) return 0.0f;

            stringstream input(line);
            float value;
            char extra;

            if ((input >> value) && !(input >> extra) &&
                isfinite(value) && value >= 0.0f && value <= 100.0f) {
                return value;
            }

            cout << "Invalid marks. Enter a number from 0 to 100.\n";
        }
    }

    // Read non-empty text
    string readText(const string& prompt) const {
        string value;

        while (true) {
            cout << prompt;
            if (!getline(cin, value)) return "";

            if (value.find_first_not_of(" \t") == string::npos) {
                cout << "This field cannot be empty.\n";
            }
            else if (value.find('|') != string::npos) {
                cout << "The character | is not allowed.\n";
            }
            else {
                return value;
            }
        }
    }

    // Find student by ID
    int findStudentIndex(int id) const {
        for (size_t i = 0; i < students.size(); ++i) {
            if (students[i].id == id)
                return static_cast<int>(i);
        }

        return -1;
    }

    // Save records to file
    bool saveData() const {
        ofstream file(filename);

        if (!file)
            return false;

        for (const Student& student : students) {
            file << student.id << '|'
                 << student.name << '|'
                 << student.course << '|'
                 << student.marks << '\n';
        }

        return file.good();
    }

    // Load records from file
    void loadData() {
        ifstream file(filename);

        if (!file)
            return;

        string record;

        while (getline(file, record)) {
            stringstream row(record);

            string idText, name, course, marksText;

            if (!getline(row, idText, '|') ||
                !getline(row, name, '|') ||
                !getline(row, course, '|') ||
                !getline(row, marksText)) {
                continue;
            }

            stringstream idInput(idText);
            stringstream marksInput(marksText);

            int id;
            float marks;
            char extra;

            if (!(idInput >> id) || (idInput >> extra) ||
                !(marksInput >> marks) || (marksInput >> extra)) {
                continue;
            }

            if (id <= 0 || name.empty() || course.empty() ||
                !isfinite(marks) || marks < 0 || marks > 100 ||
                findStudentIndex(id) != -1) {
                continue;
            }

            students.push_back({id, name, course, marks});
        }
    }

    // Add student
    void addStudent() {
        cout << "\n--- Add Student ---\n";

        Student student;

        while (true) {
            student.id = readInt("Enter student ID: ");

            if (student.id <= 0) {
                cout << "ID must be positive.\n";
            }
            else if (findStudentIndex(student.id) != -1) {
                cout << "This ID already exists.\n";
            }
            else {
                break;
            }
        }

        student.name = readText("Enter student name: ");
        student.course = readText("Enter course: ");
        student.marks = readMarks();

        students.push_back(student);

        if (saveData()) {
            cout << "Student added and saved successfully.\n";
        }
        else {
            students.pop_back();
            cout << "Error: Could not save the record.\n";
        }
    }

    // Display all students
    void displayStudents() const {
        cout << "\n--- All Student Records ---\n";

        if (students.empty()) {
            cout << "No student records found.\n";
            return;
        }

        cout << left
             << setw(10) << "ID"
             << setw(25) << "Name"
             << setw(20) << "Course"
             << right << setw(10) << "Marks" << '\n';

        cout << string(65, '-') << '\n';

        for (const Student& student : students) {
            cout << left
                 << setw(10) << student.id
                 << setw(25) << student.name.substr(0, 24)
                 << setw(20) << student.course.substr(0, 19)
                 << right << fixed << setprecision(2)
                 << setw(10) << student.marks << '\n';
        }
    }

    // Search student
    void searchStudent() const {
        cout << "\n--- Search Student ---\n";

        int id = readInt("Enter student ID: ");
        int index = findStudentIndex(id);

        if (index == -1) {
            cout << "Student not found.\n";
            return;
        }

        const Student& student = students[index];

        cout << "\nStudent Found!\n";
        cout << "ID: " << student.id << '\n';
        cout << "Name: " << student.name << '\n';
        cout << "Course: " << student.course << '\n';
        cout << "Marks: " << student.marks << '\n';
    }

    // Update student
    void updateStudent() {
        cout << "\n--- Update Student ---\n";

        int id = readInt("Enter student ID to update: ");
        int index = findStudentIndex(id);

        if (index == -1) {
            cout << "Student not found.\n";
            return;
        }

        Student oldStudent = students[index];

        cout << "Enter new details:\n";

        students[index].name = readText("New name: ");
        students[index].course = readText("New course: ");
        students[index].marks = readMarks();

        if (saveData()) {
            cout << "Student updated successfully.\n";
        }
        else {
            students[index] = oldStudent;
            cout << "Saving failed. Original record restored.\n";
        }
    }

    // Delete student
    void deleteStudent() {
        cout << "\n--- Delete Student ---\n";

        int id = readInt("Enter student ID to delete: ");
        int index = findStudentIndex(id);

        if (index == -1) {
            cout << "Student not found.\n";
            return;
        }

        cout << "Delete record for "
             << students[index].name << "? (y/n): ";

        string answer;
        getline(cin, answer);

        if (answer != "y" && answer != "Y") {
            cout << "Deletion cancelled.\n";
            return;
        }

        Student deletedStudent = students[index];

        students.erase(students.begin() + index);

        if (saveData()) {
            cout << "Student deleted successfully.\n";
        }
        else {
            students.insert(students.begin() + index, deletedStudent);
            cout << "Saving failed. Original record restored.\n";
        }
    }

    // Sort students by marks
    void sortByMarks() {
        if (students.empty()) {
            cout << "No records to sort.\n";
            return;
        }

        sort(students.begin(), students.end(),
             [](const Student& a, const Student& b) {
                 return a.marks > b.marks;
             });

        if (saveData()) {
            cout << "Students sorted by marks.\n";
        }
        else {
            cout << "Sorted in memory, but could not save order.\n";
        }

        displayStudents();
    }

    // Show statistics
    void showStatistics() const {
        cout << "\n--- Student Statistics ---\n";

        if (students.empty()) {
            cout << "No records available.\n";
            return;
        }

        float total = 0;

        const Student* highest = &students[0];
        const Student* lowest = &students[0];

        for (const Student& student : students) {
            total += student.marks;

            if (student.marks > highest->marks)
                highest = &student;

            if (student.marks < lowest->marks)
                lowest = &student;
        }

        cout << fixed << setprecision(2);

        cout << "Total students: " << students.size() << '\n';

        cout << "Average marks: "
             << total / students.size() << '\n';

        cout << "Highest marks: " << highest->marks
             << " (" << highest->name << ")\n";

        cout << "Lowest marks: " << lowest->marks
             << " (" << lowest->name << ")\n";
    }

public:
    StudentManagementSystem() {
        loadData();
    }

    // Main menu
    void run() {
        while (true) {
            cout << "\n====================================\n";
            cout << "       STUDENT MANAGEMENT SYSTEM\n";
            cout << "====================================\n";

            cout << "1. Add Student\n";
            cout << "2. Display All Students\n";
            cout << "3. Search Student\n";
            cout << "4. Update Student\n";
            cout << "5. Delete Student\n";
            cout << "6. Sort Students by Marks\n";
            cout << "7. Show Statistics\n";
            cout << "8. Exit\n";

            cout << "====================================\n";

            int choice = readInt("Enter your choice: ");

            switch (choice) {
                case 1:
                    addStudent();
                    break;

                case 2:
                    displayStudents();
                    break;

                case 3:
                    searchStudent();
                    break;

                case 4:
                    updateStudent();
                    break;

                case 5:
                    deleteStudent();
                    break;

                case 6:
                    sortByMarks();
                    break;

                case 7:
                    showStatistics();
                    break;

                case 8:
                    cout << "Thank you for using the system!\n";
                    return;

                default:
                    cout << "Invalid choice. Select 1-8.\n";
            }
        }
    }
};

int main() {
    StudentManagementSystem system;
    system.run();

    return 0;
}
