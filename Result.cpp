#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Student {
    string name;
    map<string, double> marks;
};

map<string, Student> students;

const string FILE_NAME = "students.txt";

// Grade and GPA calculation
pair<string, double> gradePoint(double mark) {
    if (mark >= 80) return {"A+", 4.00};
    if (mark >= 75) return {"A", 3.75};
    if (mark >= 70) return {"A-", 3.50};
    if (mark >= 65) return {"B+", 3.25};
    if (mark >= 60) return {"B", 3.00};
    if (mark >= 55) return {"B-", 2.75};
    if (mark >= 50) return {"C+", 2.50};
    if (mark >= 45) return {"C", 2.25};
    if (mark >= 40) return {"D", 2.00};

    return {"F", 0.00};
}

// Calculate GPA
double calculateGPA(Student s) {
    if (s.marks.empty())
        return 0.0;

    double total = 0;

    for (auto course : s.marks) {
        total += gradePoint(course.second).second;
    }

    return total / s.marks.size();
}

// Load data from file
void loadData() {
    ifstream file(FILE_NAME);

    if (!file.is_open())
        return;

    int totalStudents;

    if (!(file >> totalStudents))
        return;

    file.ignore(10000, '\n');

    for (int i = 0; i < totalStudents; i++) {
        string id, name;
        int totalCourses;

        getline(file, id);
        getline(file, name);

        file >> totalCourses;
        file.ignore(10000, '\n');

        Student s;
        s.name = name;

        for (int j = 0; j < totalCourses; j++) {
            string course;
            double mark;

            getline(file, course);

            file >> mark;
            file.ignore(10000, '\n');

            s.marks[course] = mark;
        }

        students[id] = s;
    }

    file.close();
}

// Save data to file
void saveData() {
    ofstream file(FILE_NAME);

    file << students.size() << endl;

    for (auto item : students) {
        file << item.first << endl;
        file << item.second.name << endl;
        file << item.second.marks.size() << endl;

        for (auto course : item.second.marks) {
            file << course.first << endl;
            file << course.second << endl;
        }
    }

    file.close();
}

// Read marks
double readMark() {
    double mark;

    while (true) {
        cout << "Enter marks (0-100): ";

        if (cin >> mark && mark >= 0 && mark <= 100) {
            cin.ignore(10000, '\n');
            return mark;
        }

        cout << "Invalid marks! Try again.\n";

        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Add student
void addStudent() {
    string id, name;

    cout << "Student ID: ";
    getline(cin, id);

    if (id.empty()) {
        cout << "ID cannot be empty.\n";
        return;
    }

    if (students.count(id)) {
        cout << "Student ID already exists.\n";
        return;
    }

    cout << "Student Name: ";
    getline(cin, name);

    students[id].name = name;

    saveData();

    cout << "Student added successfully!\n";
}

// Add or update marks
void addMarks() {
    string id, course;

    cout << "Student ID: ";
    getline(cin, id);

    if (!students.count(id)) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Course Name: ";
    getline(cin, course);

    if (course.empty()) {
        cout << "Course name cannot be empty.\n";
        return;
    }

    double mark = readMark();

    students[id].marks[course] = mark;

    saveData();

    cout << "Marks saved successfully!\n";
}

// View student result
void viewResult() {
    string id;

    cout << "Student ID: ";
    getline(cin, id);

    if (!students.count(id)) {
        cout << "Student not found.\n";
        return;
    }

    Student s = students[id];

    cout << "\nStudent Name: " << s.name << endl;
    cout << "Student ID: " << id << endl;

    cout << "\n";

    cout << left << setw(20) << "Course"
         << right << setw(10) << "Marks"
         << setw(10) << "Grade"
         << setw(10) << "GP" << endl;

    for (auto course : s.marks) {
        auto result = gradePoint(course.second);

        cout << left << setw(20) << course.first
             << right << setw(10) << fixed
             << setprecision(1) << course.second
             << setw(10) << result.first
             << setw(10) << setprecision(2)
             << result.second << endl;
    }

    cout << "\nGPA: "
         << fixed << setprecision(2)
         << calculateGPA(s) << endl;
}

// Merit list
void meritList() {
    vector<pair<string, Student>> ranked;

    for (auto item : students) {
        ranked.push_back(item);
    }

    sort(ranked.begin(), ranked.end(),
         [](const pair<string, Student> &a,
            const pair<string, Student> &b) {
             return calculateGPA(a.second) >
                    calculateGPA(b.second);
         });

    cout << "\n";

    cout << left << setw(8) << "Rank"
         << setw(15) << "ID"
         << setw(25) << "Name"
         << "GPA" << endl;

    int rank = 1;

    for (auto item : ranked) {
        cout << left << setw(8) << rank++
             << setw(15) << item.first
             << setw(25) << item.second.name
             << fixed << setprecision(2)
             << calculateGPA(item.second) << endl;
    }
}

// Main menu
int main() {
    loadData();

    int choice;

    do {
        cout << "\n===== Student Result System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Add/Update Marks\n";
        cout << "3. View Student Result\n";
        cout << "4. Merit List\n";
        cout << "0. Exit\n";

        cout << "Choose: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Invalid input!\n";
            continue;
        }

        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                addMarks();
                break;

            case 3:
                viewResult();
                break;

            case 4:
                meritList();
                break;

            case 0:
                saveData();
                cout << "Program closed.\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
