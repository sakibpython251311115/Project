 #include <iostream>
#include <fstream>
#include <map>
#include <vector>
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

    file << students.size()<<endl;


    for (auto item:students) {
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
