#include <iostream>
#include "UniversitySystem.h"
#include "UniversityError.h"

using namespace std;

int main()
{

    UniversitySystem university;

    try {

        // Create students
        Student s1(
            "1234567890", "Ali Ahmadi",
            Gender::Male, "09123456789", 100, 11
        );

        Student s2(
            "1234567891", "Reza Ahmadi",
            Gender::Male, "09123456788", 80, 11
        );

        Student s3(
            "1234567892", "Sara Mohammadi",
            Gender::Female, "09123456787", 50, 12
        );

        // Register students
        university.registerStudent(s1);
        university.registerStudent(s2);
        university.registerStudent(s3);

        cout << "Registered Students:\n";
        university.printStudents(cout);

        // Confirm students
        university.confirmStudent("1234567890");
        university.confirmStudent("1234567891");
        university.confirmStudent("1234567892");

        cout << "\nConfirmed Students:\n";
        university.printStudents(cout);

        // Reject a student
        university.rejectStudent("1234567891");

        cout << "\nAfter Rejection:\n";
        university.printStudents(cout);

        // Group students
        university.groupStudents();

        // Reports
        cout << "\nMajor Reports:\n";
        university.printMajorReports(cout);

        cout << "\nTotal Students: "
             << university.getStudentCount() << '\n';

        cout << "Total Sections: "
             << university.getSectionCount() << '\n';

    }
    catch (UniversityError& error) {
        cout << "University Error: "
             << error.getMessage() << '\n';
    }

    return 0;
}
