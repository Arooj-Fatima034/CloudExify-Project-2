
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX = 50;
struct Student
{
    int id;
    string name;
    int rollNumber;
    float math;
    float physics;
    float english;
    float average;
    char grade;
};

Student students[MAX];
int countStudents = 0;

float calculateAverage(float, float, float);
char calculateGrade(float);

void addStudent();
void displayAllStudents();
void showStatistics();

void searchStudent();
void deleteStudent();

void sortByAverage();
void sortByName();

void saveToFile();
void loadFromFile();

void showSubjectAverages();

float calculateAverage(float math, float physics, float english)
{
    return (math + physics + english) / 3.0;
}
char calculateGrade(float avg)
{
    if(avg>=90)
        return 'A';
    else if (avg>=80)
        return 'B';
    else if (avg>=70)
        return 'C';
    else if (avg>=60)
        return 'D';
    else
        return 'F';
}
void addStudent()
{
    if (countStudents==MAX)
    {
        cout<<"\nMaximum student limit reached.\n";
        return;
    }
    Student s;
    s.id=countStudents + 1;
    cin.ignore();
    cout<<"\n========== ADD STUDENT ==========\n";
    cout<<"Enter Name : ";
    getline(cin, s.name);
    cout<<"Enter Roll Number : ";
    cin>>s.rollNumber;
    do
    {
        cout<<"Enter Math Marks (0-100) : ";
        cin>>s.math;
        if (s.math<0||s.math>100)
            cout<<"Invalid! Enter again.\n";
    }
	 while (s.math < 0 || s.math > 100);
    do
    {
        cout<<"Enter Physics Marks (0-100) : ";
        cin>>s.physics;

        if (s.physics<0||s.physics>100)
            cout<<"Invalid! Enter again.\n";
    }
	 while (s.physics<0||s.physics>100);
    do
    {
        cout<<"Enter English Marks (0-100) : ";
        cin>>s.english;
        if (s.english< 0||s.english> 100)
            cout<<"Invalid! Enter again.\n";
    }
	 while (s.english < 0 || s.english > 100);

    s.average = calculateAverage(s.math,s.physics,s.english);
    s.grade = calculateGrade(s.average);
    students[countStudents] = s;
    countStudents++;
    cout<<"\nStudent Added Successfully.\n";
    cout<<"Average : " <<fixed<<setprecision(2)
         <<s.average<<endl;
    cout<<"Grade   : " <<s.grade<<endl;
}
void displayAllStudents()
{
    if (countStudents==0)
    {
        cout<<"\nNo students found.\n";
        return;
    }
    cout << "\n===============================================================================================\n";
    cout<<left
        <<setw(5)  << "ID"
        <<setw(22) << "Name"
        <<setw(12) << "Roll No"
        <<setw(10) << "Math"
        <<setw(10) << "Physics"
        <<setw(10) << "English"
        <<setw(10) << "Average"
        <<setw(8)  << "Grade"
        <<endl;
    cout << "===============================================================================================\n";
    for (int i = 0; i < countStudents; i++)
    {
        cout<<left
            <<setw(5)  << students[i].id
            <<setw(22) << students[i].name
            <<setw(12) << students[i].rollNumber
            <<setw(10) << fixed << setprecision(1) << students[i].math
            <<setw(10) << students[i].physics
            <<setw(10) << students[i].english
            <<setw(10) << students[i].average
            <<setw(8)  << students[i].grade
            <<endl;
    }
    cout<< "===============================================================================================\n";
    cout<<"Total Students : "<<countStudents << endl;
}
void showStatistics()
{
    if (countStudents == 0)
    {
        cout<<"\nNo students available.\n";
        return;
    }
    float totalAverage = 0;
    int topper = 0;
    int lowest = 0;
    int passed = 0;
    int failed = 0;

    for (int i=0;i<countStudents; i++)
    {
        totalAverage += students[i].average;
        if (students[i].average > students[topper].average)
        {
            topper = i;
        }
        if (students[i].average < students[lowest].average)
        {
            lowest = i;
        }
        if (students[i].average >= 50)
            passed++;
        else
            failed++;
    }
    cout<<"\n========== CLASS STATISTICS ==========\n";
    cout<<"Total Students : " <<countStudents<<endl;
    cout<<"Class Average  : "
        <<fixed <<setprecision(2)
        <<totalAverage / countStudents<<endl;
    cout<<"Passed         : " <<passed << endl;
    cout<<"Failed         : " <<failed << endl;
    cout<<"\n----- TOPPER -----\n";
    cout<<"Name    : " <<students[topper].name << endl;
    cout<<"Roll No : " <<students[topper].rollNumber << endl;
    cout<<"Average : " <<students[topper].average << endl;
    cout<<"Grade   : " <<students[topper].grade << endl;
    cout<<"\n----- LOWEST STUDENT -----\n";
    cout<<"Name    : " <<students[lowest].name << endl;
    cout<<"Roll No : " <<students[lowest].rollNumber << endl;
    cout<<"Average : " <<students[lowest].average << endl;
    cout<<"Grade   : " <<students[lowest].grade << endl;
}
void showSubjectAverages()
{
    if (countStudents == 0)
    {
        cout << "\nNo students available.\n";
        return;
    }
    float mathTotal = 0;
    float physicsTotal = 0;
    float englishTotal = 0;
    for (int i = 0; i < countStudents; i++)
    {
        mathTotal += students[i].math;
        physicsTotal += students[i].physics;
        englishTotal += students[i].english;
    }
    cout<< "\n========== SUBJECT AVERAGES ==========\n";
    cout<<fixed<<setprecision(2);
    cout<<"Math Average     : "
        <<mathTotal / countStudents<<endl;
    cout<<"Physics Average  : "
        <<physicsTotal / countStudents<<endl;
    cout<<"English Average  : "
        <<englishTotal / countStudents<<endl;
}
void searchStudent()
{
    if (countStudents == 0)
    {
        cout<<"\nNo students available.\n";
        return;
    }
    int roll;
    bool found = false;
    cout <<"\nEnter Roll Number to Search: ";
    cin >> roll;
    for (int i=0; i<countStudents; i++)
    {
        if (students[i].rollNumber == roll)
        {
            cout << "\n========== STUDENT FOUND ==========\n";

            cout<<"ID        : "<<students[i].id <<endl;
            cout<<"Name      : "<<students[i].name <<endl;
            cout<<"Roll No   : "<<students[i].rollNumber<<endl;
            cout<<"Math      : "<<students[i].math<<endl;
            cout<<"Physics   : "<<students[i].physics<<endl;            
			cout<<"English   : "<<students[i].english<<endl;
            cout<<"Average   : "<<fixed<<setprecision(2)<<students[i].average<<endl;
            cout<<"Grade     : "<<students[i].grade<<endl;
            found = true;
            break;
        }
    }
    if (!found)
    {
        cout <<"\nStudent not found.\n";
    }
}
void deleteStudent()
{
    if (countStudents==0)
    {
        cout<<"\nNo students available.\n";
        return;
    }
    int id;
    bool found = false;
    cout<<"\nEnter Student ID to Delete: ";
    cin >> id;
    for (int i=0; i<countStudents;i++)
    {
        if (students[i].id==id)
        {
            for (int j=i;j<countStudents-1;j++)
            {
                students[j]=students[j + 1];
            }
            countStudents--;
            for (int k=0;k<countStudents;k++)
            {
                students[k].id=k + 1;
            }
            cout<<"\nStudent deleted successfully.\n";
            found=true;
            break;
        }
    }
    if (!found)
    {
        cout<<"\nInvalid Student ID.\n";
    }
}
void sortByAverage()
{
    if (countStudents==0)
    {
        cout<<"\nNo students available.\n";
        return;
    }
    for(int i=0;i<countStudents-1;i++)
    {
        for(int j=0;j<countStudents-i-1;j++)
        {
            if (students[j].average > students[j + 1].average)
            {
                Student temp=students[j];
                students[j]=students[j + 1];
                students[j + 1]=temp;
            }
        }
    }
    for(int i=0; i<countStudents; i++)
    {
        students[i].id=i + 1;
    }
    cout << "\nStudents sorted by average successfully.\n";
}
void sortByName()
{
    if (countStudents == 0)
    {
        cout << "\nNo students available.\n";
        return;
    }
    for (int i=0; i<countStudents-1; i++)
    {
        for (int j=0; j<countStudents-i - 1; j++)
        {
            if (students[j].name>students[j + 1].name)
            {
                Student temp=students[j];
                students[j]=students[j + 1];
                students[j + 1]=temp;
            }
        }
    }
    for (int i=0; i<countStudents; i++)
    {
        students[i].id = i + 1;
    }
    cout<<"\nStudents sorted alphabetically.\n";
}
void saveToFile()
{
    ofstream file("students.txt");
    if (!file)
    {
        cout << "\nError creating file.\n";
        return;
    }
    file<<countStudents<< endl;
    for(int i=0; i<countStudents; i++)
    {
        file<<students[i].id<<endl;
        file<<students[i].name<<endl;
        file<<students[i].rollNumber<<endl;
        file<<students[i].math<<endl;
        file<<students[i].physics<<endl;
        file<<students[i].english<<endl;
    }
    file.close();
    cout<<"\nData saved successfully.\n";
}
void loadFromFile()
{
    ifstream file("students.txt");
    if (!file)
    {
        return;
    }
    file>>countStudents;
    file.ignore();

    for (int i=0; i<countStudents; i++)
    {
        file>>students[i].id;
        file.ignore();

        getline(file, students[i].name);

        file>>students[i].rollNumber;
        file>>students[i].math;
        file>>students[i].physics;
        file>>students[i].english;
        file.ignore();

        students[i].average=calculateAverage(students[i].math,students[i].physics,students[i].english);
        students[i].grade=calculateGrade(students[i].average);
    }
    file.close();
    cout<<"Previous data loaded successfully.\n";
}
int main()
{
    loadFromFile();
    int choice;
    do
    {
        cout<<"\n";
        cout<<"=========================================\n";
        cout<<"       STUDENT RECORD SYSTEM\n";
        cout<<"=========================================\n";
        cout<<"1. Add Student\n";
        cout<<"2. View All Students\n";
        cout<<"3. Show Statistics\n";
        cout<<"4. Sort by Average\n";
        cout<<"5. Save to File\n";
        cout<<"6. Load from File\n";
        cout<<"7. Search Student (Roll Number)\n";
        cout<<"8. Delete Student\n";
        cout<<"9. Sort by Name\n";
        cout<<"10. Subject-wise Average\n";
        cout<<"11. Exit\n";
        cout<<"=========================================\n";
        cout<<"Enter your choice: ";
        cin>>choice;
        switch (choice)
        {
        case 1:
            addStudent();
            break;

        case 2:
            displayAllStudents();
            break;

        case 3:
            showStatistics();
            break;

        case 4:
            sortByAverage();
            break;

        case 5:
            saveToFile();
            break;

        case 6:
            loadFromFile();
            break;

        case 7:
            searchStudent();
            break;

        case 8:
            deleteStudent();
            break;

        case 9:
            sortByName();
            break;

        case 10:
            showSubjectAverages();
            break;

        case 11:
            saveToFile();
            cout<<"\nThank you for using Student Record System.\n";
            break;
        default:
            cout<<"\nInvalid choice! Please try again.\n";
        }
    } while (choice != 11);
    return 0;
}
