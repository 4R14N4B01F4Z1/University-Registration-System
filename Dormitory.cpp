#include "Dormitory.h"
#include <iostream>

using namespace std;

// Constructor
Dormitory::Dormitory(const string& name, Gender gender, int capacity)
    : name(name),
      gender(gender),
      residents(new Student[capacity]),
      residentCount(0),
      capacity(capacity),
      waitlist(new Student[10]),
      waitlistCount(0),
      waitlistCapacity(10) {
}

// Copy Constructor
Dormitory::Dormitory(const Dormitory& other)
    : name(other.name),
      gender(other.gender),
      residents(new Student[other.capacity]),
      residentCount(other.residentCount),
      capacity(other.capacity),
      waitlist(new Student[other.waitlistCapacity]),
      waitlistCount(other.waitlistCount),
      waitlistCapacity(other.waitlistCapacity) {

    try {
        for (int i = 0; i < residentCount; i++) {
            residents[i] = other.residents[i];
        }

        for (int i = 0; i < waitlistCount; i++) {
            waitlist[i] = other.waitlist[i];
        }
    }
    catch (...) {
        delete[] residents;
        delete[] waitlist;
        throw;
    }
}

// Assignment Operator
Dormitory& Dormitory::operator=(const Dormitory& other) {

    if (this == &other)
        return *this;

    Student* newResidents = new Student[other.capacity];
    Student* newWaitlist = nullptr;

    try {
        newWaitlist = new Student[other.waitlistCapacity];

        for (int i = 0; i < other.residentCount; i++) {
            newResidents[i] = other.residents[i];
        }

        for (int i = 0; i < other.waitlistCount; i++) {
            newWaitlist[i] = other.waitlist[i];
        }
    }
    catch (...) {
        delete[] newResidents;
        delete[] newWaitlist;
        throw;
    }

    delete[] residents;
    delete[] waitlist;

    residents = newResidents;
    waitlist = newWaitlist;

    name = other.name;
    gender = other.gender;

    capacity = other.capacity;
    residentCount = other.residentCount;

    waitlistCapacity = other.waitlistCapacity;
    waitlistCount = other.waitlistCount;

    return *this;
}

// Destructor
Dormitory::~Dormitory()
{
    delete[] residents;
    delete[] waitlist;
}

// Increase Waitlist Capacity
void Dormitory::resizeWaitlist()
{

    if (waitlistCount < waitlistCapacity)
        return;

    int newCapacity = waitlistCapacity * 2;

    Student* newWaitlist = new Student[newCapacity];

    try {
        for (int i = 0; i < waitlistCount; i++) {
            newWaitlist[i] = waitlist[i];
        }
    }
    catch (...) {
        delete[] newWaitlist;
        throw;
    }

    delete[] waitlist;

    waitlist = newWaitlist;
    waitlistCapacity = newCapacity;
}

// Assign Students

void Dormitory::assignStudents(const Student students[], int count) {

    residentCount = 0;
    waitlistCount = 0;

    // Count eligible students
    int eligibleCount = 0;

    for (int i = 0; i < count; i++) {

        if (students[i].getStatus() == Status::Confirmed &&
            students[i].getWantsDorm() &&
            students[i].getGender() == gender) {

            eligibleCount++;
        }
    }

    // Create temporary dynamic array
    Student* eligible = new Student[eligibleCount];

    try {

        int index = 0;

        // Collect eligible students
        for (int i = 0; i < count; i++) {

            if (students[i].getStatus() == Status::Confirmed &&
                students[i].getWantsDorm() &&
                students[i].getGender() == gender) {

                eligible[index] = students[i];
                index++;
            }
        }

        // Sort by entrance exam rank
        for (int i = 0; i < eligibleCount - 1; i++) {

            for (int j = 0; j < eligibleCount - i - 1; j++) {

                if (eligible[j + 1] < eligible[j]) {

                    Student temp = eligible[j];
                    eligible[j] = eligible[j + 1];
                    eligible[j + 1] = temp;
                }
            }
        }

        // Assign students to dormitory or waitlist
        for (int i = 0; i < eligibleCount; i++) {

            if (residentCount < capacity) {

                residents[residentCount] = eligible[i];
                residentCount++;
            }
            else {

                resizeWaitlist();

                waitlist[waitlistCount] = eligible[i];
                waitlistCount++;
            }
        }
    }
    catch (...) {
        delete[] eligible;
        throw;
    }

    delete[] eligible;
}


// Get Name
string Dormitory::getName() const {
    return name;
}

// Get Resident Count
int Dormitory::getResidentCount() const {
    return residentCount;
}

// Get Waitlist Count
int Dormitory::getWaitlistCount() const {
    return waitlistCount;
}

// Get Resident
const Student* Dormitory::getResident(int index) const {

    if (index < 0 || index >= residentCount)
        return nullptr;

    return &residents[index];
}

// Get Waitlisted Student
const Student* Dormitory::getWaitlistedStudent(int index) const {

    if (index < 0 || index >= waitlistCount)
        return nullptr;

    return &waitlist[index];
}

// Print Report
void Dormitory::printReport() const {

    cout << "\nDormitory: " << name << endl;

    cout << "Accepted Students: " << residentCount << endl;

    for (int i = 0; i < residentCount; i++) {
        cout << residents[i] << endl;
    }

    cout << "\nWaiting List: " << waitlistCount << endl;

    for (int i = 0; i < waitlistCount; i++) {
        cout << waitlist[i] << endl;
    }
}
