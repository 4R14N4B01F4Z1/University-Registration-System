#include "Diploma.h"
#include "Student.h"

using namespace std;

Diploma::Diploma(double average, int graduationYear)
{
    this->average = average;
    this->graduationYear = graduationYear;
}

double Diploma::getAverage() const
{
    return average;
}

int Diploma::getGraduationYear() const
{
    return graduationYear;
}

string Diploma::getType() const
{
    return "Diploma";
}

string Diploma::describe() const 
{
    return "Average: " + to_string(average) +
           " | Graduation Year: " + to_string(graduationYear);
}

bool Diploma::isValid(const Student& student) const
{
    return average >= 12.0 &&
           average <= 20.0 &&
           (graduationYear == 1404 || graduationYear == 1405);
}

Document* Diploma::clone() const
{
    return new Diploma(*this);
}
