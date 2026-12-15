#include "Section.h"
#include "UniversityError.h"

using namespace std;

// Default Constructor
Section::Section() {
    sectionId = 0;
    majorCode = 0;
    studentCount = 0;
}

// Parameterized Constructor
Section::Section(int sectionId, int majorCode) {
    this->sectionId = sectionId;
    this->majorCode = majorCode;
    studentCount = 0;
}

// Getters
int Section::getSectionId() const {
    return sectionId;
}

int Section::getMajorCode() const {
    return majorCode;
}

int Section::getStudentCount() const {
    return studentCount;
}

// Check Capacity
bool Section::isFull() const {
    return studentCount >= 20;
}

// Operator +=
Section& Section::operator+=(const Student& student) {

    if (isFull()) {
        throw UniversityError("Section is full");
    }

    if (student.getStatus() != Status::Confirmed) {
        throw UniversityError("Student is not confirmed");
    }

    if (student.getMajorCode() != majorCode) {
        throw UniversityError("Student major does not match section");
    }

    students[studentCount] = student;
    studentCount++;

    return *this;
}

// Get Student
Student Section::getStudent(int index) const {

    if (index < 0 || index >= studentCount) {
        throw UniversityError("Invalid student index");
    }

    return students[index];
}
