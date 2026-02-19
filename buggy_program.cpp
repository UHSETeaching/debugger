#include <iostream>
#include <vector>
#include <string>
#include <numeric>

struct Student {
    std::string name;
    std::vector<int> grades;
};

double calculateAverage(const Student& s) {
    // BUG 1: Division by zero if grades is empty
    int sum = std::accumulate(s.grades.begin(), s.grades.end(), 0);
    return static_cast<double>(sum) / s.grades.size();
}

Student* findStudent(std::vector<Student>& students, const std::string& name) {
    for (auto& s : students) {
        if (s.name == name) {
            return &s;
        }
    }
    return nullptr; // Returns null if not found
}

void printStudentInfo(Student* s) {
    // BUG 2: Null pointer dereference if s is nullptr
    std::cout << "Student: " << s->name << std::endl;
    std::cout << "Average Grade: " << calculateAverage(*s) << std::endl;
}

int main() {
    std::vector<Student> classroom;

    // Adding some initial data
    classroom.push_back({"Alice", {90, 85, 92}});
    classroom.push_back({"Bob", {}}); // Bob has no grades yet (Triggers BUG 1)

    std::cout << "Welcome to the Classroom Manager (Buggy Version)" << std::endl;
    
    std::string action;
    while (true) {
        std::cout << "\nEnter action (avg/find/exit): ";
        std::cin >> action;

        if (action == "exit") break;

        if (action == "avg") {
            std::string name;
            std::cout << "Enter student name: ";
            std::cin >> name;
            Student* s = findStudent(classroom, name);
            if (s) {
                std::cout << name << "'s average: " << calculateAverage(*s) << std::endl;
            } else {
                std::cout << "Student not found." << std::endl;
            }
        } else if (action == "find") {
            std::string name;
            std::cout << "Enter student name: ";
            std::cin >> name;
            Student* s = findStudent(classroom, name);
            // Intentional bug: calling printStudentInfo even if student is not found
            // This will crash if s is nullptr
            printStudentInfo(s); 
        }
    }

    return 0;
}
