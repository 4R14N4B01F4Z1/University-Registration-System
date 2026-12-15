#ifndef SECTION_H
#define SECTION_H

#include "Student.h"

class Section {
private:
    int sectionId;
    int majorCode;
    Student students[20];
    int studentCount;

public:
    Section();
    Section(int sectionId, int majorCode);

    int getSectionId() const;
    int getMajorCode() const;
    int getStudentCount() const;

    bool isFull() const;

    Section& operator+=(const Student& student);

    Student getStudent(int index) const;
};

#endif
