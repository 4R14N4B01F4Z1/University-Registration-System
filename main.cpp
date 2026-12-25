#include <iostream>
#include <exception>

#include "UniversitySystem.h"
#include "NationalCard.h"
#include "Diploma.h"
#include "UniversityError.h"

using namespace std;

int main() {
    try {
        UniversitySystem system;

        // Create students
        Student ali(
            "1234567890",
            "Ali Ahmadi",
            Gender::Male,
            "09123456789",
            100,
            11,
            true
        );

        Student reza(
            "1234567891",
            "Reza Ahmadi",
            Gender::Male,
            "09123456788",
            80,
            11,
            true
        );

        Student sara(
            "1234567892",
            "Sara Mohammadi",
            Gender::Female,
            "09123456787",
            50,
            12,
            true
        );

        // Attach documents to Ali
        ali.setDocument(0, new NationalCard("1234567890"));
        ali.setDocument(1, new Diploma(18.5, 1404));

        // Attach documents to Reza
        reza.setDocument(0, new NationalCard("1234567891"));
        reza.setDocument(1, new Diploma(17.0, 1405));

        // Attach documents to Sara
        sara.setDocument(0, new NationalCard("1234567892"));
        sara.setDocument(1, new Diploma(19.0, 1404));

        // Register students
        system.registerStudent(ali);
        system.registerStudent(reza);
        system.registerStudent(sara);

        cout << "\n===== REGISTERED STUDENTS =====\n";
        system.printStudents(cout);

        // Confirm students
        system.confirmStudent("1234567890");
        system.confirmStudent("1234567891");
        system.confirmStudent("1234567892");

        cout << "\n===== CONFIRMED STUDENTS =====\n";
        system.printStudents(cout);

        // Group students
        system.groupStudents();

        cout << "\n===== DORMITORY ASSIGNMENT =====\n";
        system.assignDormitories();

        // Print dormitory reports
        system.printDormitoryReports();

        cout << "\n===== MAJOR REPORTS =====\n";
        system.printMajorReports(cout);


        // ===== STUDENT DEEP COPY TEST =====
        cout << "\n===== STUDENT DEEP COPY TEST =====\n";

        // Test Copy Constructor
        Student copiedAli = ali;

        // Change original document
        ali.setDocument(0, new NationalCard("0000000000"));

        if (copiedAli.hasValidDocuments()) {
            cout << "Copy Constructor: PASSED\n";
        } else {
            cout << "Copy Constructor: FAILED\n";
        }

        // Test Copy Assignment
        Student assignedAli;
        assignedAli = copiedAli;

        // Change copied student's document
        copiedAli.setDocument(1, new Diploma(10.0, 1404));

        if (assignedAli.hasValidDocuments()) {
            cout << "Copy Assignment: PASSED\n";
        } else {
            cout << "Copy Assignment: FAILED\n";
        }


        // ===== UNIVERSITY SYSTEM DEEP COPY TEST =====
        cout << "\n===== UNIVERSITY SYSTEM DEEP COPY TEST =====\n";

        // Test Copy Constructor
        UniversitySystem copiedSystem = system;

        copiedSystem.rejectStudent("1234567890");

        const Student* originalAli =
            system.findStudent("1234567890");

        const Student* copiedAliStudent =
            copiedSystem.findStudent("1234567890");

        if (originalAli != nullptr &&
            copiedAliStudent != nullptr &&
            originalAli->getStatus() == Status::Confirmed &&
            copiedAliStudent->getStatus() == Status::Rejected) {
            cout << "Copy Constructor: PASSED\n";
        } else {
            cout << "Copy Constructor: FAILED\n";
        }

        // Test Copy Assignment
        UniversitySystem assignedSystem;
        assignedSystem = system;

        assignedSystem.rejectStudent("1234567891");

        const Student* originalReza =
            system.findStudent("1234567891");

        const Student* assignedReza =
            assignedSystem.findStudent("1234567891");

        if (originalReza != nullptr &&
            assignedReza != nullptr &&
            originalReza->getStatus() == Status::Confirmed &&
            assignedReza->getStatus() == Status::Rejected) {
            cout << "Copy Assignment: PASSED\n";
        } else {
            cout << "Copy Assignment: FAILED\n";
        }



    }
    catch (const UniversityError& error) {
        cout << "\nUniversity Error: "
             << error.getMessage() << endl;
    }
    catch (const exception& error) {
        cout << "\nStandard Error: "
             << error.what() << endl;
    }

    return 0;
}
