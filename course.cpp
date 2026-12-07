
#include <iostream>
#include <string>
using namespace std;

class Course
{
    int courseId;
    string courseName;
    int totalLessons;
    int capacity;
    int enrolledCount;

public:

    Course()
    {
        courseId = 0;
        totalLessons = 0;
        capacity = 0;
        enrolledCount = 0;
    }

    void setCourse(int id, string name, int lessons, int seats)
    {
        courseId = id;
        courseName = name;
        totalLessons = lessons;
        capacity = seats;
    }

    void displayCourse()
    {
        cout << "Course ID: " << courseId << endl;
        cout << "Course Name: " << courseName << endl;
        cout << "Total Lessons: " << totalLessons << endl;
        cout << "Course Capacity: " << capacity << endl;
        cout << "Enrolled Learners: " << enrolledCount << endl;
    }
};


class Learner
{
    int learnerId;
    string learnerName;

public:

    Learner()
    {
        learnerId = 0;
    }

    void setLearner(int id, string name)
    {
        learnerId = id;
        learnerName = name;
    }

    void displayLearner()
    {
        cout << "Learner ID: " << learnerId << endl;
        cout << "Learner Name: " << learnerName << endl;
    }
};


int main()
{
    Course courses[10];
    Learner learners[50];

    return 0;
}
