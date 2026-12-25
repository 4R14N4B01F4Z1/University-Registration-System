
#ifndef UNIVERSITYSYSTEM_H
#define UNIVERSITYSYSTEM_H

#include <string>
#include <iosfwd>

#include "Student.h"
#include "Major.h"
#include "Section.h"

#include "Dormitory.h"

class UniversitySystem
{
    private:
    Student* students;
    int studentCount;
    int capacity;

    Major majors[3];
    Section sections[6];

    Dormitory boysDormitory;
    Dormitory girlsDormitory;

    int sectionCount;

    Student* findStudentByNationalId(const std::string& nationalId);
    Major* findMajorByCode(int majorCode);

    void resizeStudents();

    public:
    UniversitySystem();

    // Rule of Three
    UniversitySystem(const UniversitySystem& other);
    UniversitySystem& operator=(const UniversitySystem& other);
    ~UniversitySystem();

    void registerStudent(const Student& student);
    void confirmStudent(const std::string& nationalId);
    void rejectStudent(const std::string& nationalId);

    const Student* findStudent(const std::string& nationalId) const;

    void groupStudents();

    void printStudents(std::ostream& out) const;
    void printMajorReports(std::ostream& out) const;

    int getStudentCount() const;
    int getSectionCount() const;

    void assignDormitories();
    void printDormitoryReports() const;
};

#endif
