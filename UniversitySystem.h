
#ifndef UNIVERSITYSYSTEM_H
#define UNIVERSITYSYSTEM_H

#include <string>
#include <iosfwd>

#include "Student.h"
#include "Major.h"
#include "Section.h"

class UniversitySystem
{

    private:
    Student students[100];
    Major majors[3];
    Section sections[6];

    int studentCount;
    int sectionCount;

    Student* findStudentByNationalId(
        const std::string& nationalId
    );

    Major* findMajorByCode(int majorCode);


    public:
    UniversitySystem();

    // Registration
    void registerStudent(const Student& student);

    // Student Management
    void confirmStudent(const std::string& nationalId);
    void rejectStudent(const std::string& nationalId);

    // Search
    const Student* findStudent(
        const std::string& nationalId
    ) const;

    // Grouping
    void groupStudents();

    // Reports
    void printStudents(std::ostream& out) const;
    void printMajorReports(std::ostream& out) const;

    // Getters
    int getStudentCount() const;
    int getSectionCount() const;
};

#endif
