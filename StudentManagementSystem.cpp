#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <iomanip>
using namespace std;

class Student {
public:
    int id;
    string name;
    int age;
    string course;
    float marks;
};

// Function to add a student
void addStudent() {
    Student s;
    ofstream file("students.txt", ios::app);

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    // Check for duplicate ID
    ifstream checkFile("students.txt");
    Student temp;
    bool exists = false;

    while (checkFile >> temp.id) {
        checkFile.ignore();
        getline(checkFile, temp.name);
        checkFile >> temp.age;
        checkFile.ignore();
        getline(checkFile, temp.course);
        checkFile >> temp.marks;

        if (temp.id == s.id) {
            exists = true;
            break;
        }
    }
    checkFile.close();

    if (exists) {
        cout << "\nStudent ID already exists!\n";
        file.close();
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Student Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Course: ";
    getline(cin, s.course);

    cout << "Enter Marks: ";
    cin >> s.marks;

    file << s.id << "\n"
         << s.name << "\n"
         << s.age << "\n"
         << s.course << "\n"
         << s.marks << "\n";

    file.close();

    cout << "\nStudent added successfully!\n";
}

// Function to display all students
void displayStudents() {
    Student s;
    ifstream file("students.txt");

    if (!file) {
        cout << "\nNo student records found!\n";
        return;
    }

    cout << "\n========== STUDENT RECORDS ==========\n";

    cout << left
         << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Age"
         << setw(20) << "Course"
         << "Marks\n";

    cout << "------------------------------------------------------------\n";

    bool found = false;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name);

        file >> s.age;
        file.ignore();

        getline(file, s.course);
        file >> s.marks;

        cout << left
             << setw(10) << s.id
             << setw(20) << s.name
             << setw(10) << s.age
             << setw(20) << s.course
             << s.marks << "\n";

        found = true;
    }

    if (!found) {
        cout << "No student records available.\n";
    }

    file.close();
}

// Function to search and update student
void updateStudent() {
    Student s;
    int searchID;
    bool found = false;

    ifstream inFile("students.txt");
    
    if(!inFile){
    	cout<<"\No student records found!\n";
    	return;
	}
	
    ofstream outFile("temp.txt");

    cout << "\nEnter Student ID to update: ";
    cin >> searchID;

    while (inFile >> s.id) {
        inFile.ignore();
        getline(inFile, s.name);

        inFile >> s.age;
        inFile.ignore();

        getline(inFile, s.course);
        inFile >> s.marks;

        if (s.id == searchID) {
            found = true;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter New Course: ";
            getline(cin, s.course);

            cout << "Enter New Marks: ";
            cin >> s.marks;
        }

        outFile << s.id << "\n"
                << s.name << "\n"
                << s.age << "\n"
                << s.course << "\n"
                << s.marks << "\n";
    }

    inFile.close();
    outFile.close();

    if (found) {
        if(remove("students.txt")==0&&
        rename("temp.txt", "students.txt")==0){
        	
        cout << "\nStudent updated successfully!\n";
        
    } else {
    	cout<<"\nFile replacement failed!\n";
    } 
    
	} else {
        remove("temp.txt");
        cout << "\nStudent ID not found!\n";
    }


// Function to delete student
void deleteStudent() {
    Student s;
    int searchID;
    bool found = false;

    ifstream inFile("students.txt");
    ofstream outFile("temp.txt");

    cout << "\nEnter Student ID to delete: ";
    cin >> searchID;

    while (inFile >> s.id) {
        inFile.ignore();
        getline(inFile, s.name);

        inFile >> s.age;
        inFile.ignore();

        getline(inFile, s.course);
        inFile >> s.marks;

        if (s.id == searchID) {
            found = true;
            continue;
        }

        outFile << s.id << "\n"
                << s.name << "\n"
                << s.age << "\n"
                << s.course << "\n"
                << s.marks << "\n";
    }

    inFile.close();
    outFile.close();

    if (found) {
        remove("students.txt");
        rename("temp.txt", "students.txt");
        cout << "\nStudent deleted successfully!\n";
    } else {
        remove("temp.txt");
        cout << "\nStudent ID not found!\n";
    }
}

// Main menu
int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "      STUDENT MANAGEMENT SYSTEM     \n";
        cout << "====================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "====================================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                cout << "\nThank you for using Student Management System!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 5);

    return 0;
	}
}

