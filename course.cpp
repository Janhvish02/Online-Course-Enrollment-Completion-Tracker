#include <iostream>
#include <string>
using namespace std;

class Course
{
    string studentName;
    string courseName;
    int totalLessons;
    int completedLessons;

    public:
    void enroll(string s, string c, int total)
    {
        studentName = s;
        courseName = c;
        totalLessons = total;
        completedLessons = 0;
    }
};