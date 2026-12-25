
#include "UniversitySystem.h"

#include "OperationError.h"
#include "NotFoundError.h"
#include "InvalidInputError.h"

#include <iostream>

using namespace std;

// Constructor
UniversitySystem::UniversitySystem()
    : students(new Student[10]),
      studentCount(0),
      capacity(10),
      sectionCount(0),
      boysDormitory("Lavizan-Boys", Gender::Male, 20),
      girlsDormitory("Lavizan-Girls", Gender::Female, 20) {

    majors[0] = Major(11, "Computer Engineering", 40);
    majors[1] = Major(12, "Electrical Engineering", 40);
    majors[2] = Major(13, "Mechanical Engineering", 30);
}

// Copy Constructor
UniversitySystem::UniversitySystem(const UniversitySystem& other)
    : students(new Student[other.capacity]),
      studentCount(other.studentCount),
      capacity(other.capacity),
      sectionCount(other.sectionCount),
      boysDormitory(other.boysDormitory),
      girlsDormitory(other.girlsDormitory) {

    try {
        for (int i = 0; i < studentCount; i++) {
            students[i] = other.students[i];
        }

        for (int i = 0; i < 3; i++) {
            majors[i] = other.majors[i];
        }

        for (int i = 0; i < 6; i++) {
            sections[i] = other.sections[i];
        }
    }
    catch (...) {
        delete[] students;
        throw;
    }
}

// Copy Assignment Operator
UniversitySystem& UniversitySystem::operator=(const UniversitySystem& other) {

    if (this == &other)
        return *this;

    Student* newStudents = new Student[other.capacity];

    try {
        for (int i = 0; i < other.studentCount; i++) {
            newStudents[i] = other.students[i];
        }
    }
    catch (...) {
        delete[] newStudents;
        throw;
    }

    // Copy other members
    for (int i = 0; i < 3; i++) {
        majors[i] = other.majors[i];
    }

    for (int i = 0; i < 6; i++) {
        sections[i] = other.sections[i];
    }

    boysDormitory = other.boysDormitory;
    girlsDormitory = other.girlsDormitory;

    delete[] students;

    students = newStudents;
    capacity = other.capacity;
    studentCount = other.studentCount;
    sectionCount = other.sectionCount;

    return *this;
}

// Destructor
UniversitySystem::~UniversitySystem() {
    delete[] students;
}

// Resize Dynamic Array
void UniversitySystem::resizeStudents() {

    if (studentCount < capacity)
        return;

    int newCapacity = capacity * 2;

    Student* newStudents = new Student[newCapacity];

    try {
        for (int i = 0; i < studentCount; i++) {
            newStudents[i] = students[i];
        }
    }
    catch (...) {
        delete[] newStudents;
        throw;
    }

    delete[] students;

    students = newStudents;
    capacity = newCapacity;
}

// Find Student by National ID
Student* UniversitySystem::findStudentByNationalId(
    const string& nationalId) {

    for (int i = 0; i < studentCount; i++) {
        if (students[i].getNationalId() == nationalId)
            return &students[i];
    }

    return nullptr;
}

// Find Major by Code
Major* UniversitySystem::findMajorByCode(int majorCode) {

    for (int i = 0; i < 3; i++) {
        if (majors[i].getCode() == majorCode)
            return &majors[i];
    }

    return nullptr;
}

// Register Student
void UniversitySystem::registerStudent(const Student& student) {

    if (student.getStatus() != Status::Registered) {
        throw OperationError("Student status is not Registered.");
    }

    if (findStudentByNationalId(student.getNationalId()) != nullptr) {
        throw OperationError("Student already exists.");
    }

    string errorMessage;

    if (!student.validate(errorMessage)) {
        throw InvalidInputError(errorMessage);
    }

    Major* major = findMajorByCode(student.getMajorCode());

    if (major == nullptr) {
        throw NotFoundError("Major not found.");
    }

    if (major->isFull()) {
        throw OperationError("Major capacity is full.");
    }

    resizeStudents();

    major->addStudent();

    try {
        students[studentCount] = student;
    }
    catch (...) {
        major->removeStudent();
        throw;
    }

    studentCount++;
}

// Confirm Student
void UniversitySystem::confirmStudent(const string& nationalId) {

    Student* student = findStudentByNationalId(nationalId);

    if (student == nullptr) {
        throw NotFoundError("Student not found.");
    }

    student->confirm();
}

// Reject Student
void UniversitySystem::rejectStudent(const string& nationalId) {

    Student* student = findStudentByNationalId(nationalId);

    if (student == nullptr) {
        throw NotFoundError("Student not found.");
    }

    if (student->getStatus() == Status::Rejected) {
        throw OperationError("Student is already rejected.");
    }

    int majorCode = student->getMajorCode();

    student->reject();

    Major* major = findMajorByCode(majorCode);

    if (major != nullptr) {
        major->removeStudent();
    }
}

// Find Student (Const)
const Student* UniversitySystem::findStudent(
    const string& nationalId) const {

    for (int i = 0; i < studentCount; i++) {
        if (students[i].getNationalId() == nationalId)
            return &students[i];
    }

    return nullptr;
}

// Group Students into Sections
void UniversitySystem::groupStudents() {

    sectionCount = 0;

    for (int i = 0; i < 6; i++) {
        sections[i] = Section();
    }

    Student* selected = new Student[studentCount];

    try {
        for (int m = 0; m < 3; m++) {

            int majorCode = majors[m].getCode();
            int count = 0;

            for (int i = 0; i < studentCount; i++) {

                if (students[i].getStatus() == Status::Confirmed &&
                    students[i].getMajorCode() == majorCode) {

                    selected[count] = students[i];
                    count++;
                }
            }

            // Sort by rank
            for (int i = 0; i < count - 1; i++) {
                for (int j = 0; j < count - i - 1; j++) {

                    if (selected[j + 1] < selected[j]) {
                        Student temp = selected[j];
                        selected[j] = selected[j + 1];
                        selected[j + 1] = temp;
                    }
                }
            }

            if (count == 0)
                continue;

            int requiredSections = (count + 19) / 20;

            for (int i = 0; i < requiredSections; i++) {

                sections[sectionCount] =
                    Section(sectionCount + 1, majorCode);

                sectionCount++;
            }

            int firstSection = sectionCount - requiredSections;

            for (int i = 0; i < count; i++) {

                int sectionIndex =
                    firstSection + (i % requiredSections);

                sections[sectionIndex] += selected[i];
            }
        }
    }
    catch (...) {
        delete[] selected;
        throw;
    }

    delete[] selected;
}

// Assign Dormitories
void UniversitySystem::assignDormitories() {

    boysDormitory.assignStudents(students, studentCount);

    girlsDormitory.assignStudents(students, studentCount);
}

// Print Dormitory Reports
void UniversitySystem::printDormitoryReports() const {

    boysDormitory.printReport();

    girlsDormitory.printReport();
}

// Print Students
void UniversitySystem::printStudents(ostream& out) const {

    out << "\nRegistered Students:\n";

    for (int i = 0; i < studentCount; i++) {
        out << students[i] << endl;
    }
}

// Print Major Reports
void UniversitySystem::printMajorReports(ostream& out) const {

    out << "\nMajor Reports:\n";

    for (int m = 0; m < 3; m++) {

        int count = 0;
        int totalRank = 0;
        int bestRank = 0;

        for (int i = 0; i < studentCount; i++) {

            if (students[i].getMajorCode() == majors[m].getCode() &&
                students[i].getStatus() == Status::Confirmed) {

                count++;
                totalRank += students[i].getRank();

                if (bestRank == 0 ||
                    students[i].getRank() < bestRank) {

                    bestRank = students[i].getRank();
                }
            }
        }

        out << "\nMajor: " << majors[m].getName() << endl;
        out << "Confirmed Students: " << count << endl;

        if (count > 0) {
            out << "Average Rank: "
                << static_cast<double>(totalRank) / count << endl;

            out << "Best Rank: " << bestRank << endl;
        }
        else {
            out << "Average Rank: 0" << endl;
            out << "Best Rank: 0" << endl;
        }
    }
}

// Get Student Count
int UniversitySystem::getStudentCount() const {
    return studentCount;
}

// Get Section Count
int UniversitySystem::getSectionCount() const {
    return sectionCount;
}
