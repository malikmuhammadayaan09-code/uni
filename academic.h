#pragma once
#include <string>

struct Result {
    double total = 0, average, percentage, shortage;
    char grade;
    std::string status, risk;
};

inline Result calculate(const double marks[], double attendance) {
    const int subjects = 5;
    Result r;
    for (int j = 0; j < subjects; j++) r.total += marks[j];
    r.average = r.total / subjects;
    double p = r.total / (subjects * 100.0) * 100;
    r.percentage = p;
    if (p >= 80) r.grade = 'A';
    else if (p >= 70) r.grade = 'B';
    else if (p >= 60) r.grade = 'C';
    else if (p >= 50) r.grade = 'D';
    else r.grade = 'F';
    r.status = (p >= 50) ? "Pass" : "Fail";
    r.shortage = (attendance < 75) ? 75 - attendance : 0;
    if (p < 50 || attendance < 75) r.risk = "High";
    else if (p < 60 || attendance < 85) r.risk = "Medium";
    else r.risk = "Low";
    return r;
}
