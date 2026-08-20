#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Structure used to store information about one course
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

// Removes extra spaces from the beginning and end of a string
string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r\n\"");

    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(" \t\r\n\"");
    return text.substr(first, last - first + 1);
}

// Converts a course number to uppercase
string toUpperCase(string text) {
    for (size_t i = 0; i < text.length(); ++i) {
        text[i] = toupper(text[i]);
    }
    return text;
}

// Loads course information from the CSV file
bool loadCourses(const string& fileName, vector<Course>& courses) {
	ifstream file;
	file.open(fileName.c_str());

    if (!file.is_open()) {
        cout << "Error: Could not open file " << fileName << endl;
        return false;
    }

    courses.clear();

    string line;

    while (getline(file, line)) {
        if (trim(line).empty()) {
            continue;
        }

        stringstream ss(line);
        string value;
        Course course;

        // Read course number
        if (!getline(ss, value, ',')) {
            continue;
        }
        course.courseNumber = trim(value);

        // Read course name
        if (!getline(ss, value, ',')) {
            continue;
        }
        course.courseName = trim(value);

        // Read zero or more prerequisites
        while (getline(ss, value, ',')) {
            value = trim(value);

            if (!value.empty()) {
                course.prerequisites.push_back(value);
            }
        }

        courses.push_back(course);
    }

    file.close();

    cout << "Course data loaded successfully." << endl;
    return true;
}

// Sorts and prints all courses alphanumerically
bool compareCourses(const Course& a, const Course& b) {
    return a.courseNumber < b.courseNumber;
}

void printCourseList(vector<Course> courses) {
    sort(courses.begin(), courses.end(), compareCourses);

    cout << "Here is a sample schedule:" << endl;

    for (size_t i = 0; i < courses.size(); ++i) {
        cout << courses[i].courseNumber << ", "
             << courses[i].courseName << endl;
    }
}

// Finds a course by its course number
const Course* findCourse(const vector<Course>& courses,
                         const string& courseNumber) {
    string searchNumber = toUpperCase(trim(courseNumber));

    for (size_t i = 0; i < courses.size(); ++i) {
        if (toUpperCase(courses[i].courseNumber) == searchNumber) {
            return &courses[i];
        }
    }

    return NULL;
}

// Prints one course and its prerequisite information
void printCourseInformation(const vector<Course>& courses,
                            const string& courseNumber) {
    const Course* course = findCourse(courses, courseNumber);

    if (course == NULL) {
        cout << "Course not found." << endl;
        return;
    }

    cout << course->courseNumber << ", "
         << course->courseName << endl;

    cout << "Prerequisites: ";

    if (course->prerequisites.empty()) {
        cout << "None";
    }
    else {
        for (size_t i = 0; i < course->prerequisites.size(); ++i) {
            cout << course->prerequisites[i];

            if (i < course->prerequisites.size() - 1) {
                cout << ", ";
            }
        }
    }

    cout << endl;
}

// Displays the program menu
void displayMenu() {
    cout << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << "What would you like to do? ";
}

int main() {
    vector<Course> courses;
    bool dataLoaded = false;

    cout << "Welcome to the course planner." << endl;

    int choice = 0;

    while (choice != 9) {
        displayMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Invalid input. Please enter a menu number." << endl;
            continue;
        }

        cin.ignore(10000, '\n');

        switch (choice) {

        case 1: {
            string fileName;

            cout << "Enter the file name: ";
            getline(cin, fileName);

            dataLoaded = loadCourses(fileName, courses);
            break;
        }

        case 2:
            if (!dataLoaded) {
                cout << "Please load the course data first." << endl;
            }
            else {
                printCourseList(courses);
            }
            break;

        case 3:
            if (!dataLoaded) {
                cout << "Please load the course data first." << endl;
            }
            else {
                string courseNumber;

                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);

                printCourseInformation(courses, courseNumber);
            }
            break;

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    return 0;
}
