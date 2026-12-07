
#include <iostream>
#include <string>
using namespace std;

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

    int getId()
    {
        return learnerId;
    }

    string getName()
    {
        return learnerName;
    }

    void display()
    {
        cout << learnerId << " - " << learnerName << endl;
    }
};

class Course
{
    int courseId;
    string courseName;
    int totalLessons;
    int capacity;
    int enrolledCount;
    int learnerIds[50];
    bool completed[50];

public:
    static int totalEnrolments;
    static int totalCompletions;

    Course()
    {
        courseId = 0;
        totalLessons = 0;
        capacity = 0;
        enrolledCount = 0;

        for (int i = 0; i < 50; i++)
        {
            learnerIds[i] = 0;
            completed[i] = false;
        }
    }

    void setCourse(int id, string name, int lessons, int seats)
    {
        courseId = id;
        courseName = name;
        totalLessons = lessons;
        capacity = seats;
    }

    int getId()
    {
        return courseId;
    }

    string getName()
    {
        return courseName;
    }

    void enroll(int id)
    {
        if (enrolledCount >= capacity)
            throw "Course is full!";

        for (int i = 0; i < enrolledCount; i++)
        {
            if (learnerIds[i] == id)
                throw "Duplicate enrolment!";
        }

        learnerIds[enrolledCount] = id;
        completed[enrolledCount] = false;
        enrolledCount++;

        totalEnrolments++;
    }

    void markComplete(int id)
    {
        for (int i = 0; i < enrolledCount; i++)
        {
            if (learnerIds[i] == id)
            {
                if (completed[i])
                    throw "Completion already marked!";

                completed[i] = true;
                totalCompletions++;
                return;
            }
        }

        throw "Learner is not enrolled in this course!";
    }

    void display(Learner learners[], int learnerCount)
    {
        int completedCount = 0;

        cout << "\nCourse ID: " << courseId;
        cout << "\nCourse Name: " << courseName;
        cout << "\nTotal Lessons: " << totalLessons;
        cout << "\nCapacity: " << capacity;
        cout << "\nEnrolled Learners: " << enrolledCount;
        cout << "\nLearner List:\n";

        for (int i = 0; i < enrolledCount; i++)
        {
            for (int j = 0; j < learnerCount; j++)
            {
                if (learners[j].getId() == learnerIds[i])
                {
                    cout << learners[j].getName();

                    if (completed[i])
                    {
                        cout << " - Completed";
                        completedCount++;
                    }
                    else
                    {
                        cout << " - Not Completed";
                    }

                    cout << endl;
                    break;
                }
            }
        }

        float enrolPercent = 0;
        float completePercent = 0;

        if (capacity > 0)
            enrolPercent = (enrolledCount * 100.0) / capacity;

        if (enrolledCount > 0)
            completePercent = (completedCount * 100.0) / enrolledCount;

        cout << "Enrolment Percentage: " << enrolPercent << "%";
        cout << "\nCompletion Percentage: " << completePercent << "%\n";
    }

    static void printCompletionRate()
    {
        float rate = 0;

        if (totalEnrolments > 0)
            rate = (totalCompletions * 100.0) / totalEnrolments;

        cout << "\nTotal Enrolments: " << totalEnrolments;
        cout << "\nTotal Completions: " << totalCompletions;
        cout << "\nPlatform Completion Rate: " << rate << "%\n";
    }
};

int Course::totalEnrolments = 0;
int Course::totalCompletions = 0;

int findCourse(Course courses[], int count, int id)
{
    for (int i = 0; i < count; i++)
    {
        if (courses[i].getId() == id)
            return i;
    }

    return -1;
}

int findLearner(Learner learners[], int count, int id)
{
    for (int i = 0; i < count; i++)
    {
        if (learners[i].getId() == id)
            return i;
    }

    return -1;
}

int main()
{
    Course courses[10];
    Learner learners[50];

    int courseCount = 0;
    int learnerCount = 0;
    int choice;

    do
    {
        cout << "\n===== ONLINE COURSE TRACKER =====";
        cout << "\n1. Add Course";
        cout << "\n2. Add Learner";
        cout << "\n3. Enrol Learner";
        cout << "\n4. Mark Completion";
        cout << "\n5. Platform Summary";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";

        cin >> choice;

        switch (choice)
        {
            case 1:
            {
                if (courseCount >= 10)
                {
                    cout << "Course limit reached!";
                    break;
                }

                int id, lessons, seats;
                string name;

                cout << "Enter Course ID: ";
                cin >> id;

                if (findCourse(courses, courseCount, id) != -1)
                {
                    cout << "Course already exists!";
                    break;
                }

                cout << "Enter Course Name: ";
                cin >> ws;
                getline(cin, name);

                cout << "Enter Total Lessons: ";
                cin >> lessons;

                cout << "Enter Capacity: ";
                cin >> seats;

                if (lessons <= 0 || seats <= 0 || seats > 50)
                {
                    cout << "Invalid input!";
                    break;
                }

                courses[courseCount].setCourse(id, name, lessons, seats);
                courseCount++;

                cout << "Course added successfully!";
                break;
            }

            case 2:
            {
                if (learnerCount >= 50)
                {
                    cout << "Learner limit reached!";
                    break;
                }

                int id;
                string name;

                cout << "Enter Learner ID: ";
                cin >> id;

                if (findLearner(learners, learnerCount, id) != -1)
                {
                    cout << "Learner already exists!";
                    break;
                }

                cout << "Enter Learner Name: ";
                cin >> ws;
                getline(cin, name);

                learners[learnerCount].setLearner(id, name);
                learnerCount++;

                cout << "Learner added successfully!";
                break;
            }

            case 3:
            {
                int learnerId, courseId;

                cout << "Enter Learner ID: ";
                cin >> learnerId;

                cout << "Enter Course ID: ";
                cin >> courseId;

                int li = findLearner(learners, learnerCount, learnerId);
                int ci = findCourse(courses, courseCount, courseId);

                if (li == -1 || ci == -1)
                {
                    cout << "Learner or Course not found!";
                    break;
                }

                try
                {
                    courses[ci].enroll(learnerId);
                    cout << "Enrolment successful!";
                }
                catch (const char* msg)
                {
                    cout << msg;
                }

                break;
            }

            case 4:
            {
                int learnerId, courseId;

                cout << "Enter Learner ID: ";
                cin >> learnerId;

                cout << "Enter Course ID: ";
                cin >> courseId;

                int ci = findCourse(courses, courseCount, courseId);

                if (findLearner(learners, learnerCount, learnerId) == -1 || ci == -1)
                {
                    cout << "Learner or Course not found!";
                    break;
                }

                try
                {
                    courses[ci].markComplete(learnerId);
                    cout << "Completion marked successfully!";
                }
                catch (const char* msg)
                {
                    cout << msg;
                }

                break;
            }

            case 5:
            {
                cout << "\n===== PLATFORM SUMMARY =====";

                for (int i = 0; i < courseCount; i++)
                {
                    courses[i].display(learners, learnerCount);
                }

                Course::printCompletionRate();
                break;
            }

            case 6:
                cout << "Thank you!";
                break;

            default:
                cout << "Invalid choice!";
        }

    } while (choice != 6);

    return 0;
}
