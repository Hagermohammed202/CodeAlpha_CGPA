#include <iostream>
using namespace std;
template<typename T>
void ReadPositiveNumber(T& Number,string message,int from)
{
    do {
        cout << message;
        cin >> Number;
    } while (Number < from);
}
struct stCourse {
    float grade;
    int creditHours;
};
class Student {
private:
    stCourse* courses;
    int size;
public:
    Student(int numberOfCourses)
    {
          size= numberOfCourses;
        courses = new stCourse[numberOfCourses];
    }
    void setCourses()
    {
        for (int i = 0;i < size;++i)
        {
            cout << "Enter Info about Course " << i + 1 << "\n";
            ReadPositiveNumber<float>(courses[i].grade,"Enter Valid Grade : ",0);
            ReadPositiveNumber<int>(courses[i].creditHours, "Enter Valid Credit Hours : ", 1);
        }
    }
    int CalculateTotalHours()
    {
        int totalHours = 0;
        for (int i = 0;i < size;++i)
        {
            totalHours += courses[i].creditHours;
        }
        return totalHours;
    }
    float CalculateTotalGradePoints()
    {
        float totalGradePoints = 0;
        for (int i = 0;i < size;++i)
        {
            float gradePoints = 0;
            gradePoints = (courses[i].grade * courses[i].creditHours);
            totalGradePoints += gradePoints;
        }
        return totalGradePoints;
    }
    float CalculateGPA()
    {
        return (CalculateTotalGradePoints() / CalculateTotalHours() );
    }
    void DispalyCoursesGrades()
    {
        cout << "individual course grades for you are : \n";
        for (int i = 0;i < size;++i)
        {
            cout << "Grade of course " << i + 1 << " is : " << courses[i].grade << "\n";
        }

    }
    static float Calculate_CGPA(int numberOfSemester, Student &CurrentSemester)
    {
        int totalCreditHours = CurrentSemester.CalculateTotalHours();
        float totalGradesPoints = CurrentSemester.CalculateTotalGradePoints();
        for (int i = 0;i < numberOfSemester;++i)
        {
            int numberOfCourses;
            cout << "Enter number of Courses in Semester " << i + 1<<"\n";
            cin >> numberOfCourses;
            Student student(numberOfCourses);
            student.setCourses();
            totalCreditHours += student.CalculateTotalHours();
            totalGradesPoints += student.CalculateTotalGradePoints();
        }
        return totalGradesPoints / totalCreditHours;
    }

    ~Student()
    {
        delete[] courses;
    }
};
int main()
{
    int numberOfCourses;
    cout << "Enter Number of courses you take this semester\n";
    cin >> numberOfCourses;
    Student student(numberOfCourses);
    student.setCourses();
    student.DispalyCoursesGrades();
    cout << "Final GPA for you is : " << student.CalculateGPA()<<"\n";
    char answer;
    cout << "Are this only course you enrolled[Y/N]\n";
    cin >> answer;
    if(answer=='Y'||answer=='y')
        cout << "Final CGPA for you is : " << student.CalculateGPA();
    else
    {
        int numberOfSemester;
        cout << "Enter Number of semester not including this semester\n";
        cin >> numberOfSemester;
       float CGPA=Student::Calculate_CGPA(numberOfSemester,student);
       cout << "Final CGPA for you is : " << CGPA << "\n";
    }
    return 0;
}