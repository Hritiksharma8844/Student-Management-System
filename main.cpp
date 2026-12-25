#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

struct Student {
    int id;
    string name;
    string course;
    float marks;
};

vector<Student> students;

void addStudent() {
    Student s;

    cout << "Enter ID: ";
    cin >> s.id;

    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Course: ";
    getline(cin, s.course);

    cout << "Enter Marks: ";
    cin >> s.marks;

    students.push_back(s);
    cout << "Student added successfully!\n";
}

void displayStudents() {
    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }

    for (const Student& s : students) {
        cout << "\nID: " << s.id
             << "\nName: " << s.name
             << "\nCourse: " << s.course
             << "\nMarks: " << s.marks << "\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}
