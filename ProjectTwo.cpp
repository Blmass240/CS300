#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
#include <algorithm>

using namespace std;

// Struct to store course data
struct Course {
    string courseNumber;
    string courseTitle;
    vector<string> prerequisites;
};

// Change string to uppercase for case-insensitive matching
string toUpper(string input) {
    for (auto& c : input) {
        c = toupper(c);
    }
    return input;
}

// Split string by delimiter
vector<string> split(const string& line, char delimiter) {
    vector<string> tokens;
    stringstream ss(line);
    string temp;

    while (getline(ss, temp, delimiter)) {
        tokens.push_back(temp);
    }

    return tokens;
}

// Load courses from file
vector<Course> loadCoursesFromFile(const string& filename) {
    vector<Course> courseList;
    vector<string> courseNumbers;

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "File error: could not open " << filename << endl;
        return courseList;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        vector<string> tokens = split(line, ',');

        if (tokens.size() < 2) {
            cout << "Invalid line: " << line << endl;
            continue;
        }

        Course course;
        course.courseNumber = toUpper(tokens[0]);
        course.courseTitle = tokens[1];

        for (size_t i = 2; i < tokens.size(); ++i) {
            course.prerequisites.push_back(toUpper(tokens[i]));
        }

        courseList.push_back(course);
        courseNumbers.push_back(course.courseNumber);
    }

    // Validate prerequisites
    for (const auto& course : courseList) {
        for (const auto& prereq : course.prerequisites) {
            if (find(courseNumbers.begin(), courseNumbers.end(), prereq) == courseNumbers.end()) {
                cout << "Missing prerequisite: " << prereq << " for course " << course.courseNumber << endl;
            }
        }
    }

    cout << "Courses loaded successfully." << endl;
    return courseList;
}

// Print courses alphabetically
void printAllCourses(const vector<Course>& courseList) {
    if (courseList.empty()) {
        cout << "No courses loaded." << endl;
        return;
    }

    vector<Course> sortedList = courseList;
    sort(sortedList.begin(), sortedList.end(), [](const Course& a, const Course& b) {
        return a.courseNumber < b.courseNumber;
        });

    cout << "Here is a sample schedule:" << endl;
    for (const auto& course : sortedList) {
        cout << course.courseNumber << ", " << course.courseTitle << endl;
    }
}

// Search/display course details
void searchCourse(const vector<Course>& courseList, string searchCode) {
    searchCode = toUpper(searchCode);

    for (const auto& course : courseList) {
        if (course.courseNumber == searchCode) {
            cout << course.courseNumber << ", " << course.courseTitle << endl;
            if (course.prerequisites.empty()) {
                cout << "Prerequisites: None" << endl;
            }
            else {
                cout << "Prerequisites: ";
                for (size_t i = 0; i < course.prerequisites.size(); ++i) {
                    cout << course.prerequisites[i];
                    if (i < course.prerequisites.size() - 1) {
                        cout << ", ";
                    }
                }
                cout << endl;
            }
            return;
        }
    }

    cout << "Course not found." << endl;
}

// Main menu
int main() {
    vector<Course> courseList;
    string input;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (true) {
        cout << "\n1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;
        cout << "What would you like to do? ";
        getline(cin, input);

        try {
            choice = stoi(input);
        }
        catch (...) {
            cout << input << " is not a valid option." << endl;
            continue;
        }

        switch (choice) {
        case 1: {
            cout << "Enter file name to load: ";
            string filename;
            getline(cin, filename);
            courseList = loadCoursesFromFile(filename);
            break;
        }
        case 2:
            printAllCourses(courseList);
            break;
        case 3:
            if (courseList.empty()) {
                cout << "Please load courses first." << endl;
                break;
            }
            cout << "What course do you want to know about? ";
            getline(cin, input);
            searchCourse(courseList, input);
            break;
        case 9:
            cout << "Thank you for using the course planner!" << endl;
            return 0;
        default:
            cout << input << " is not a valid option." << endl;
            break;
        }
    }

    return 0;
}