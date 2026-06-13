#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstdio>  
using namespace std;

class Student {
public:
    int    rollNo;
    string name;
    int    age;
    string course;

    void input() {
        cout << "Enter Roll Number: ";
        cin  >> rollNo;
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Age: ";
        while (!(cin >> age) || age <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Invalid age. Try again: ";
        }
        cout << "Enter Course: ";
        cin.ignore();
        getline(cin, course);
    }

    
    void inputDetails() {
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Age: ";
        while (!(cin >> age) || age <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Invalid age. Try again: ";
        }
        cout << "Enter Course: ";
        cin.ignore();
        getline(cin, course);
    }

    void display() const {
        cout << "\nRoll No : " << rollNo;
        cout << "\nName    : " << name;
        cout << "\nAge     : " << age;
        cout << "\nCourse  : " << course;
        cout << "\n----------------------";
    }
};

int readChoice() {
    int ch;
    if (!(cin >> ch)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return ch;
}

bool rollExists(int roll) {
    ifstream file("students.txt");
    if (!file) return false;
    Student s;
    while (file >> s.rollNo) {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.course);
        if (s.rollNo == roll) return true;
    }
    return false;
}

void writeStudent(ofstream& out, const Student& s) {
    out << s.rollNo << "\n"
        << s.name   << "\n"
        << s.age    << "\n"
        << s.course << "\n";
}

bool readStudent(ifstream& in, Student& s) {
    if (!(in >> s.rollNo)) return false;
    in.ignore();
    getline(in, s.name);
    in >> s.age;
    in.ignore();
    getline(in, s.course);
    return true;
}

void addStudent() {
    Student s;
    s.input();
    if (rollExists(s.rollNo)) {
        cout << "\n[!] Roll number " << s.rollNo
             << " already exists. Student NOT added.\n";
        return;
    }

    ofstream file("students.txt", ios::app);
    if (!file) { cout << "\n[!] Cannot open file.\n"; return; }
    writeStudent(file, s);
    file.close();
    cout << "\nStudent Added Successfully!\n";
}

void displayStudents() {
    ifstream file("students.txt");
    if (!file) {
        cout << "\nNo records file found. Add a student first.\n";
        return;
    }

    Student s;
    bool any = false;
    while (readStudent(file, s)) {
        s.display();
        any = true;
    }
    file.close();

    if (!any)
        cout << "\nNo records found (file is empty).\n";
}

void searchStudent() {
    int roll;
    cout << "Enter Roll Number to Search: ";
    while (!(cin >> roll)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid input. Enter a number: ";
    }

    ifstream file("students.txt");
    if (!file) { cout << "\nNo records found.\n"; return; }

    Student s;
    bool found = false;
    while (readStudent(file, s)) {
        if (s.rollNo == roll) {
            s.display();
            found = true;
            break;
        }
    }
    file.close();

    if (!found) cout << "\nStudent Not Found.\n";
}

void updateStudent() {
    int roll;
    cout << "Enter Roll Number to Update: ";
    while (!(cin >> roll)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid input. Enter a number: ";
    }

    ifstream file("students.txt");
    if (!file) { cout << "\nNo records found.\n"; return; }

    ofstream temp("temp.txt");
    Student s;
    bool found = false;

    while (readStudent(file, s)) {
        if (s.rollNo == roll) {
            found = true;
            cout << "\nCurrent details:";
            s.display();
            cout << "\n\nEnter New Details (Roll No stays " << roll << "):\n";
            s.inputDetails();
        }
        writeStudent(temp, s);
    }

    file.close();
    temp.close();

    
    if (remove("students.txt") == 0) {
        if (rename("temp.txt", "students.txt") != 0) {
            cout << "\n[!] Error renaming temporary file.\n";
            return;
        }
    } else {
        cout << "\n[!] Error removing original file.\n";
        return;
    }

    if (found) cout << "\nStudent Updated Successfully.\n";
    else       cout << "\nStudent Not Found.\n";
}

void deleteStudent() {
    int roll;
    cout << "Enter Roll Number to Delete: ";
    while (!(cin >> roll)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid input. Enter a number: ";
    }

    ifstream file("students.txt");
    if (!file) { cout << "\nNo records found.\n"; return; }

    ofstream temp("temp.txt");
    Student s;
    bool found = false;

    while (readStudent(file, s)) {
        if (s.rollNo == roll) {
            found = true;   
        } else {
            writeStudent(temp, s);
        }
    }

    file.close();
    temp.close();

   
    if (remove("students.txt") == 0) {
        if (rename("temp.txt", "students.txt") != 0) {
            cout << "\n[!] Error renaming temporary file.\n";
            return;
        }
    } else {
        cout << "\n[!] Error removing original file.\n";
        return;
    }

    if (found) cout << "\nStudent Deleted Successfully.\n";
    else       cout << "\nStudent Not Found.\n";
}

int main() {
    int choice;
    do {
        cout << "\n===== Student Management System =====";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";

        choice = readChoice();   

        switch (choice) {
            case 1: addStudent(); 
            break;
            case 2: displayStudents();
            break;
            case 3: searchStudent();  
            break;
            case 4: updateStudent();  
            break;
            case 5: deleteStudent();  
            break;
            case 6: cout << "\nProgram Ended.\n"; 
            break;
            default: cout << "\nInvalid Choice. Try again.\n";
        }
    } while (choice != 6);

    return 0;
}