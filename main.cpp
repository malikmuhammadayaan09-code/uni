#include "academic.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

const int capacity = 100, subjects = 5;
int studentCount = 0;
string name[capacity], rollNo[capacity], status[capacity], risk[capacity];
double marks[capacity][subjects], attendance[capacity], total[capacity];
double average[capacity], percentage[capacity], shortage[capacity];
char grade[capacity];

// Read the entire line so names can contain spaces.
string readText(string prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) exit(0);
        size_t first = line.find_first_not_of(" \t\r");
        if (first != string::npos)
            return line.substr(first, line.find_last_not_of(" \t\r") - first + 1);
        cout << "Enter a value.\n";
    }
}

double readScore(string prompt) {
    while (true) {
        istringstream input(readText(prompt));
        double value;
        char extra;
        if (input >> value && !(input >> extra) && value >= 0 && value <= 100)
            return value;
        cout << "Enter a number from 0 to 100.\n";
    }
}

int findRoll(string key) {
    for (int i = 0; i < studentCount; i++)
        if (rollNo[i] == key) return i;
    return -1;
}

void addStudent() {
    if (studentCount == capacity) {
        cout << "Records full.\n";
        return;
    }
    int i = studentCount;
    name[i] = readText("Name: ");
    rollNo[i] = readText("Roll number: ");
    while (findRoll(rollNo[i]) != -1) {
        cout << "Duplicate roll number.\n";
        rollNo[i] = readText("New roll number: ");
    }
    for (int j = 0; j < subjects; j++) {
        marks[i][j] = readScore("Subject " + to_string(j + 1) + ": ");
    }
    attendance[i] = readScore("Attendance (%): ");
    Result r = calculate(marks[i], attendance[i]);
    total[i] = r.total;
    average[i] = r.average;
    percentage[i] = r.percentage;
    grade[i] = r.grade;
    status[i] = r.status;
    shortage[i] = r.shortage;
    risk[i] = r.risk;
    studentCount++;
    cout << "Record added.\n";
}

void display(int i) {
    cout << name[i] << " [" << rollNo[i] << "]\nMarks:";
    for (int j = 0; j < subjects; j++) cout << ' ' << marks[i][j];
    cout << "\nTotal " << total[i] << "/500 | Average " << average[i]
         << " | Percentage " << percentage[i] << "% | Attendance " << attendance[i]
         << "%\nGrade " << grade[i] << " | " << status[i] << " | Risk " << risk[i] << '\n';
}

void summary() {
    double sum = 0;
    int passes = 0;
    for (int i = 0; i < studentCount; i++) {
        sum += percentage[i];
        if (status[i] == "Pass") passes++;
    }
    cout << "Class average " << sum / studentCount << "% | Pass rate "
         << 100.0 * passes / studentCount << "%\n";
}

int main() {
    cout << fixed << setprecision(2);
    int choice;
    do {
        cout << "\n1 Add Student Record\n2 Display All Student Records\n"
             << "3 Search Student by Roll Number\n4 Academic Risk Analysis\n"
             << "5 Class Performance Summary\n6 Exit\n";
        istringstream input(readText("Choice: "));
        char extra;
        if (!(input >> choice) || input >> extra) choice = 0;
        if (choice >= 2 && choice <= 5) {
            if (studentCount == 0) {
                cout << "No records.\n";
                continue;
            }
        }
        switch (choice) {
            case 1: addStudent(); break;
            case 2:
                for (int i = 0; i < studentCount; i++) display(i);
                break;
            case 3: {
                int i = findRoll(readText("Roll number: "));
                if (i >= 0) display(i);
                else cout << "Roll number not found.\n";
                break;
            }
            case 4:
                for (int i = 0; i < studentCount; i++)
                    cout << name[i] << " [" << rollNo[i] << "] | Percentage "
                         << percentage[i] << "% | Attendance " << attendance[i]
                         << "% | Risk " << risk[i] << " | Shortage " << shortage[i]
                         << " percentage points\n";
                break;
            case 5: summary(); break;
            case 6: cout << "Exiting.\n"; break;
            default: cout << "Choose 1 to 6.\n";
        }
    } while (choice != 6);
}

