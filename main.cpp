#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

class Student
{
public:
    int rollNo;
    string name;
    int age;
    string department;
     
    void input()
    {
        cout << "Enter Roll Number: ";
        cin >> rollNo;

        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;

        cin.ignore();

        cout << "Enter Department: ";
        getline(cin, department);
    }

    void display()
    {
        cout << left << setw(10) << rollNo
             << setw(25) << name
             << setw(10) << age
             << setw(20) << department << endl;
    }
};

vector<Student> students;

void saveToFile()
{
    ofstream file("students.txt");

    for (auto s : students)
    {
        file << s.rollNo << "\n";
        file << s.name << "\n";
        file << s.age << "\n";
        file << s.department << "\n";
    }

    file.close();
}

void loadFromFile()
{
    students.clear();

    ifstream file("students.txt");

    Student s;

    while (file >> s.rollNo)
    {
        file.ignore();
        getline(file, s.name);
        file >> s.age;
        file.ignore();
        getline(file, s.department);

        students.push_back(s);
    }

    file.close();
}

void addStudent()
{
    Student s;
    s.input();
    students.push_back(s);
    saveToFile();

    cout << "\nStudent Added Successfully\n";
}

void displayStudents()
{
    if (students.empty())
    {
        cout << "\nNo Records Found\n";
        return;
    }

    cout << "\n-------------------------------------------------------------\n";
    cout << left << setw(10) << "Roll No"
         << setw(25) << "Name"
         << setw(10) << "Age"
         << setw(20) << "Department" << endl;
    cout << "-------------------------------------------------------------\n";

    for (auto s : students)
    {
        s.display();
    }
}

void searchStudent()
{
    int roll;

    cout << "Enter Roll Number to Search: ";
    cin >> roll;

    for (auto s : students)
    {
        if (s.rollNo == roll)
        {
            cout << "\nStudent Found\n";
            cout << "----------------------------------------\n";
            cout << "Roll No: " << s.rollNo << endl;
            cout << "Name: " << s.name << endl;
            cout << "Age: " << s.age << endl;
            cout << "Department: " << s.department << endl;
            return;
        }
    }

    cout << "\nStudent Not Found\n";
}

void updateStudent()
{
    int roll;

    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    for (auto &s : students)
    {
        if (s.rollNo == roll)
        {
            cin.ignore();

            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;

            cin.ignore();

            cout << "Enter New Department: ";
            getline(cin, s.department);

            saveToFile();

            cout << "\nStudent Record Updated Successfully\n";
            return;
        }
    }

    cout << "\nStudent Not Found\n";
}

void deleteStudent()
{
    int roll;

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    for (int i = 0; i < students.size(); i++)
    {
        if (students[i].rollNo == roll)
        {
            students.erase(students.begin() + i);
            saveToFile();

            cout << "\nStudent Deleted Successfully\n";
            return;
        }
    }

    cout << "\nStudent Not Found\n";
}

int main()
{
    loadFromFile();

    int choice;

    do
    {
        cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";
        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addStudent();
            break;

        case 2:
            displayStudents();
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
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice\n";
        }

    } while (choice != 6);

    return 0;
}