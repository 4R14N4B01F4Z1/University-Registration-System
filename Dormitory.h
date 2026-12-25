#ifndef DORMITORY_H
#define DORMITORY_H

#include <string>
#include "Student.h"

class Dormitory
{
    private:
    std::string name;
    Gender gender;

    Student* residents;
    int residentCount;
    int capacity;

    Student* waitlist;
    int waitlistCount;
    int waitlistCapacity;

    void resizeWaitlist();

    public:
    Dormitory(const std::string& name, Gender gender,
              int capacity = 20);

    // Rule of Three
    Dormitory(const Dormitory& other);
    Dormitory& operator=(const Dormitory& other);
    ~Dormitory();

    void assignStudents(const Student students[], int count);

    std::string getName() const;
    int getResidentCount() const;
    int getWaitlistCount() const;

    const Student* getResident(int index) const;
    const Student* getWaitlistedStudent(int index) const;

    void printReport() const;
};

#endif
