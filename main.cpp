
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Student {
    int id;
    string name;
    string course;
    float marks;
};

class StudentManagementSystem {
private:
    vector<Student> students;
    const string filename = "students.txt";

    // Read a valid integer
    int readInt(const string& message) {
        int value;
        string line;

        while (true) {
            cout << message;
            getline(cin, line);

            stringstream ss(line);

            if (ss >> value && !(ss >> ws).eof()) {
                cout << "Invalid input. Enter a whole number.\n";
                continue;
            }

            if (ss.fail()) {
                cout << "Invalid input. Try again.\n";
                continue;
            }

            return value;
        }
    }

    // Read valid marks between 0 and 100
    float readMarks() {
        float marks;
        string line;

        while (true) {
            cout << "Enter Marks (0-100): ";
            getline(cin, line);

            stringstream ss(line);

            if (!(ss >> marks) || !(ss >> ws).eof()) {
                cout << "Please enter a valid number.\n";
                continue;
            }

            if (marks < 0 || marks > 100) {
                cout << "Marks must be between 0 and 100.\n";
                continue;
            }

            return marks;
        }
    }

    // Read non-empty text without the file delimiter
    string readText(const string& message) {
        string value;

        while (true) {
            cout << message;
            getline(cin, value);

            if (value.empty() ||
                value.find_first_not_of(" \t") == string::npos) {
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

    int findStudentIndex(int id) {
        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            if (students[i].id == id) {
                return i;
            }
        }
        return -1;
    }

    // Load records from file
    void loadData() {
        ifstream file(filename);

        if (!file.is_open()) {
            return;
        }

        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            Student s;
            string marksText;

            if (!getline(ss, line, '|')) {
                continue;
            }

            stringstream idStream(line);

            if (!(idStream >> s.id) || !(idStream >> ws).eof()) {
                continue;
            }

            if (!getline(ss, s.name, '|') ||
                !getline(ss, s.course, '|') ||
                !getline(ss, marksText)) {
                continue;
            }

            stringstream marksStream(marksText);

            if (!(marksStream >> s.marks) ||
                !(marksStream >> ws).eof()) {
                continue;
            }

            if (s.id <= 0 || s.name.empty() || s.course.empty() ||
                s.marks < 0 || s.marks > 100 ||
                findStudentIndex(s.id) != -1) {
                continue;
            }

            students.push_back(s);
        }

        file.close();
    }

    // Save records to file
    void saveData() {
        ofstream file(filename);

        if (!file.is_open()) {
            cout << "Error: Could not save student records.\n";
            return;
        }

        for (const Student& s : students) {
            file << s.id << "|"
                 << s.name << "|"
                 << s.course << "|"
                 << s.marks << "\n";
        }

        file.close();
    }

    void addStudent() {
        Student s;

        cout << "\n--- Add Student ---\n";

        while (true) {
            s.id = readInt("Enter Student ID: ");

            if (s.id <= 0) {
                cout << "ID must be positive.\n";
            }
            else if (findStudentIndex(s.id) != -1) {
                cout << "This ID already exists. Try another.\n";
            }
            else {
                break;
            }
        }

        s.name = readText("Enter Student Name: ");
        s.course = readText("Enter Course: ");
        s.marks = readMarks();

        students.push_back(s);
        saveData();

        cout << "Student added successfully!\n";
    }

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
             << setw(10) << "Marks" << "\n";

        cout << string(65, '-') << "\n";

        for (const Student& s : students) {
            cout << left
                 << setw(10) << s.id
                 << setw(25) << s.name
                 << setw(20) << s.course
                 << fixed << setprecision(2)
                 << setw(10) << s.marks << "\n";
        }
    }

    void searchStudent() const {
        cout << "\n--- Search Student ---\n";

        int id = readInt("Enter Student ID: ");

        for (const Student& s : students) {
            if (s.id == id) {
                cout << "\nStudent Found!\n";
                cout << "ID: " << s.id << "\n";
                cout << "Name: " << s.name << "\n";
                cout << "Course: " << s.course << "\n";
                cout << "Marks: " << s.marks << "\n";
                return;
            }
        }

        cout << "Student not found.\n";
    }

    void updateStudent() {
        cout << "\n--- Update Student ---\n";

        int id = readInt("Enter Student ID to update: ");
        int index = findStudentIndex(id);

        if (index == -1) {
            cout << "Student not found.\n";
            return;
        }

        cout << "Enter new details:\n";

        students[index].name = readText("Enter New Name: ");
        students[index].course = readText("Enter New Course: ");
        students[index].marks = readMarks();

        saveData();

        cout << "Student updated successfully!\n";
    }

    void deleteStudent() {
        cout << "\n--- Delete Student ---\n";

        int id = readInt("Enter Student ID to delete: ");
        int index = findStudentIndex(id);

        if (index == -1) {
            cout << "Student not found.\n";
            return;
        }

        cout << "Student: " << students[index].name << "\n";
        cout << "Are you sure you want to delete? (y/n): ";

        string confirmation;
        getline(cin, confirmation);

        if (confirmation == "y" || confirmation == "Y") {
            students.erase(students.begin() + index);
            saveData();
            cout << "Student deleted successfully!\n";
        } else {
            cout << "Deletion cancelled.\n";
        }
    }

    void sortByMarks() {
        sort(students.begin(), students.end(),
             [](const Student& a, const Student& b) {
                 return a.marks > b.marks;
             });

        cout << "Students sorted by marks (highest first).\n";
        displayStudents();
    }

    void showStatistics() const {
        cout << "\n--- Student Statistics ---\n";

        if (students.empty()) {
            cout << "No records available.\n";
            return;
        }

        float total = 0;
        const Student* highest = &students[0];
        const Student* lowest = &students[0];

        for (const Student& s : students) {
            total += s.marks;

            if (s.marks > highest->marks) {
                highest = &s;
            }

            if (s.marks < lowest->marks) {
                lowest = &s;
            }
        }

        cout << fixed << setprecision(2);
        cout << "Total Students: " << students.size() << "\n";
        cout << "Average Marks: "
             << total / students.size() << "\n";

        cout << "Highest Marks: " << highest->marks
             << " (" << highest->name << ")\n";

        cout << "Lowest Marks: " << lowest->marks
             << " (" << lowest->name << ")\n";
    }

public:
    StudentManagementSystem() {
        loadData();
    }

    void run() {
        int choice;

        do {
            cout << "\n====================================\n";
            cout << "      STUDENT MANAGEMENT SYSTEM\n";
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

            choice = readInt("Enter your choice: ");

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
                    break;

                default:
                    cout << "Invalid choice. Please try again.\n";
            }

        } while (choice != 8);
    }
};

int main() {
    StudentManagementSystem system;
    system.run();

    return 0;
}

