#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

class Student
{
private:
    int rollNo;
    char name[50];
    int age;
    char gender[10];
    char course[30];
    int semester;
    float marks;
    char grade;
    char phone[15];
    char address[100];

public:

    void addStudent()
    {
        cout << "\nEnter Roll Number: ";
        cin >> rollNo;

        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Age: ";
        cin >> age;

        cin.ignore();

        cout << "Enter Gender: ";
        cin.getline(gender, 10);

        cout << "Enter Course: ";
        cin.getline(course, 30);

        cout << "Enter Semester: ";
        cin >> semester;

        cout << "Enter Marks: ";
        cin >> marks;

        cin.ignore();

        cout << "Enter Phone Number: ";
        cin.getline(phone, 15);

        cout << "Enter Address: ";
        cin.getline(address, 100);

        calculateGrade();

        cout << "\nStudent Added Successfully!\n";
    }

    void calculateGrade()
    {
        if(marks >= 90)
            grade = 'A';

        else if(marks >= 80)
            grade = 'B';

        else if(marks >= 70)
            grade = 'C';

        else if(marks >= 60)
            grade = 'D';

        else
            grade = 'F';
    }

    void displayStudent()
    {
        cout << "\n===================================";
        cout << "\nRoll Number : " << rollNo;
        cout << "\nName        : " << name;
        cout << "\nAge         : " << age;
        cout << "\nGender      : " << gender;
        cout << "\nCourse      : " << course;
        cout << "\nSemester    : " << semester;
        cout << "\nMarks       : " << marks;
        cout << "\nGrade       : " << grade;
        cout << "\nPhone       : " << phone;
        cout << "\nAddress     : " << address;
        cout << "\n===================================\n";
    }

    int getRollNo()
    {
        return rollNo;
    }

    void updateStudent()
    {
        cin.ignore();

        cout << "\nEnter New Phone Number: ";
        cin.getline(phone, 15);

        cout << "Enter New Address: ";
        cin.getline(address, 100);

        cout << "Enter New Marks: ";
        cin >> marks;

        calculateGrade();

        cout << "\nStudent Updated Successfully!\n";
    }
};

void addRecord()
{
    Student s;

    ofstream outFile("student.dat", ios::binary | ios::app);

    s.addStudent();

    outFile.write(reinterpret_cast<char*>(&s), sizeof(s));

    outFile.close();
}

void displayRecords()
{
    Student s;

    ifstream inFile("student.dat", ios::binary);

    while(inFile.read(reinterpret_cast<char*>(&s), sizeof(s)))
    {
        s.displayStudent();
    }

    inFile.close();
}

void searchStudent()
{
    Student s;

    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    ifstream inFile("student.dat", ios::binary);

    while(inFile.read(reinterpret_cast<char*>(&s), sizeof(s)))
    {
        if(s.getRollNo() == roll)
        {
            s.displayStudent();
            found = true;
            break;
        }
    }

    inFile.close();

    if(!found)
    {
        cout << "\nStudent Not Found!\n";
    }
}

void updateRecord()
{
    Student s;

    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    fstream file("student.dat", ios::binary | ios::in | ios::out);

    while(file.read(reinterpret_cast<char*>(&s), sizeof(s)))
    {
        if(s.getRollNo() == roll)
        {
            s.updateStudent();

            int pos = (-1) * static_cast<int>(sizeof(s));

            file.seekp(pos, ios::cur);

            file.write(reinterpret_cast<char*>(&s), sizeof(s));

            found = true;

            break;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nStudent Not Found!\n";
    }
}

void deleteRecord()
{
    Student s;

    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    ifstream inFile("student.dat", ios::binary);

    ofstream outFile("temp.dat", ios::binary);

    while(inFile.read(reinterpret_cast<char*>(&s), sizeof(s)))
    {
        if(s.getRollNo() == roll)
        {
            found = true;
        }
        else
        {
            outFile.write(reinterpret_cast<char*>(&s), sizeof(s));
        }
    }

    inFile.close();
    outFile.close();

    remove("student.dat");

    rename("temp.dat", "student.dat");

    if(found)
    {
        cout << "\nStudent Deleted Successfully!\n";
    }
    else
    {
        cout << "\nStudent Not Found!\n";
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n====================================";
        cout << "\n    STUDENT MANAGEMENT SYSTEM";
        cout << "\n====================================";

        cout << "\n1. Add Student";
        cout << "\n2. Display All Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addRecord();
                break;

            case 2:
                displayRecords();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateRecord();
                break;

            case 5:
                deleteRecord();
                break;

            case 6:
                cout << "\nExiting Program...\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}