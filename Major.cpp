
#include "Major.h"

using namespace std;

// Constructor
Major::Major(int code, const string& name, int capacity)
{
    this->code = code;
    this->name = name;
    this->capacity = capacity > 0 ? capacity : 0;
    this->currentCount = 0;
}

// Getters
int Major::getCode() const
{
    return code;
}

string Major::getName() const
{
    return name;
}

int Major::getCapacity() const
{
    return capacity;
}

int Major::getCurrentCount() const
{
    return currentCount;
}

// Check Capacity
bool Major::isFull() const
{
    return currentCount >= capacity;
}

// Add Student
bool Major::addStudent()
{
    if (isFull())
    {
        return false;
    }

    currentCount++;

    return true;
}

// Remove Student
void Major::removeStudent()
{
    if (currentCount > 0)
    {
        currentCount--;
    }
}


int Major::getRemainingCapacity() const
{
    return capacity - currentCount;
}

bool Major::isValidCode() const
{
    return code == 11 ||
           code == 12 ||
           code == 13;
}

bool Major::isValid() const
{
    return isValidCode() &&
           !name.empty() &&
           capacity > 0;
}

Major::Major()
{
    code = 0;
    name = "";
    capacity = 0;
    currentCount = 0;
}
