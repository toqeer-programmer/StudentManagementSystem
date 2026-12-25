#include <iostream>  // Used for input and output
#include <fstream>   // Used for file handling
#include <vector>    // Used to store multiple students
#include <string>    // Used for string variables
#include <limits>    // Used to clear invalid input

using namespace std;

// Class to store individual student information
class Student {
public:
    int rollNo;
    string name;
    float marks;

    // Constructor to initialize student data
    Student(int r, string n, float m) {
        rollNo = r;
        name = n;
        marks = m;
    }

    // Function to calculate grade based on marks
    string getGrade() {
        if (marks >= 80)
            return "A";
        else if (marks >= 70)
            return "B";
        else if (marks >= 60)
            return "C";
        else if (marks >= 50)
            return "D";
        else
            return "F";
    }

    // Function to display student information
    void display() {
        cout << "\nRoll Number: " << rollNo;
        cout << "\nName: " << name;
        cout << "\nMarks: " << marks;
        cout << "\nGrade: " << getGrade() << endl;
    }
};

// Class to manage all student records
class StudentManagement {
private:
    vector<Student> students;

    // Save all student records into a text file
    void saveToFile() {
        ofstream file("students.txt");

        if (!file) {
            cout << "Error saving file!\n";
            return;
        }

        for (const Student& s : students) {
            file << s.rollNo << "|"
                 << s.name << "|"
                 << s.marks << endl;
        }

        file.close();
    }

    // Load previously saved student records
    void loadFromFile() {
        ifstream file("students.txt");

        if (!file)
            return;

        string roll, name, marks;

        while (getline(file, roll, '|') &&
               getline(file, name, '|') &&
               getline(file, marks)) {

            try {
                int r = stoi(roll);
                float m = stof(marks);

                if (r > 0 && m >= 0 && m <= 100)
                    students.emplace_back(r, name, m);
            }
            catch (...) {
                // Skip invalid records instead of stopping the program
            }
        }

        file.close();
    }

    // Find a student using their roll number
    int findStudent(int rollNo) {
        for (int i = 0; i < students.size(); i++) {
            if (students[i].rollNo == rollNo)
                return i;
        }

        return -1; // Return -1 if student is not found
    }

public:
    // Constructor loads saved records when program starts
    StudentManagement() {
        loadFromFile();
    }

    // Function to add a new student
    void addStudent() {
        int rollNo;
        string name;
        float marks;

        cout << "\nEnter Roll Number: ";
        if (!(cin >> rollNo) || rollNo <= 0) {
            cout << "Invalid roll number!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        // Check whether roll number already exists
        if (findStudent(rollNo) != -1) {
            cout << "Roll number already exists!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Student Name: ";
        getline(cin, name);

        cout << "Enter Marks (0-100): ";
        if (!(cin >> marks) || marks < 0 || marks > 100) {
            cout << "Invalid marks!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        // Create a student object and add it to the vector
        students.emplace_back(rollNo, name, marks);

        saveToFile();

        cout << "\nStudent Added Successfully!\n";
    }

    // Function to display all student records
    void viewStudents() {
        if (students.empty()) {
            cout << "\nNo Student Records Found!\n";
            return;
        }

        cout << "\n===== ALL STUDENTS =====\n";

        for (Student& s : students) {
            s.display();
            cout << "----------------------\n";
        }
    }

    // Function to search for a student
    void searchStudent() {
        int rollNo;

        cout << "\nEnter Roll Number to Search: ";
        if (!(cin >> rollNo)) {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int index = findStudent(rollNo);

        if (index != -1) {
            cout << "\nStudent Found!\n";
            students[index].display();
        }
        else {
            cout << "\nStudent Not Found!\n";
        }
    }

    // Function to update existing student information
    void updateStudent() {
        int rollNo;

        cout << "\nEnter Roll Number to Update: ";
        if (!(cin >> rollNo)) {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int index = findStudent(rollNo);

        if (index == -1) {
            cout << "\nStudent Not Found!\n";
            return;
        }

        string newName;
        float newMarks;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Name: ";
        getline(cin, newName);

        cout << "Enter New Marks (0-100): ";
        if (!(cin >> newMarks) || newMarks < 0 || newMarks > 100) {
            cout << "Invalid marks! Update cancelled.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        // Update student details only after valid input
        students[index].name = newName;
        students[index].marks = newMarks;

        saveToFile();

        cout << "\nStudent Updated Successfully!\n";
    }

    // Function to delete a student record
    void deleteStudent() {
        int rollNo;

        cout << "\nEnter Roll Number to Delete: ";
        if (!(cin >> rollNo)) {
            cout << "Invalid input!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        int index = findStudent(rollNo);

        if (index == -1) {
            cout << "\nStudent Not Found!\n";
            return;
        }

        // Remove the selected student from the vector
        students.erase(students.begin() + index);

        saveToFile();

        cout << "\nStudent Deleted Successfully!\n";
    }

    // Main menu to control the student management system
    void menu() {
        int choice;

        do {
            cout << "\n================================";
            cout << "\n     STUDENT MANAGEMENT SYSTEM";
            cout << "\n================================";
            cout << "\n1. Add Student";
            cout << "\n2. View All Students";
            cout << "\n3. Search Student";
            cout << "\n4. Update Student";
            cout << "\n5. Delete Student";
            cout << "\n6. Exit";
            cout << "\nEnter Your Choice: ";

            if (!(cin >> choice)) {
                cout << "\nPlease enter a valid number!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            // Execute the function selected by the user
            switch (choice) {
                case 1:
                    addStudent();
                    break;

                case 2:
                    viewStudents();
                    break;

                case 3:
                    searchStudent();
                    break;

                case 4:
                    updateStudent();
                    break;

                case 5:
                    deleteStudent();
                    break;

                case 6:
                    cout << "\nThank you for using the system!\n";
                    break;

                default:
                    cout << "\nInvalid Choice! Try Again.\n";
            }

        } while (choice != 6);
    }
};

// Program execution starts from main()
int main() {

    // Create an object of StudentManagement class
    StudentManagement system;

    // Display the main menu
    system.menu();

    return 0;
}