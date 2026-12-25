
#include "Person.h"

using namespace std;

Person::Person()
{
    nationalId = "";
    fullName = "";
    phone = "";
}

Person::Person(
    const string& nationalId,
    const string& fullName,
    const string& phone
) {
    this->nationalId = nationalId;
    this->fullName = fullName;
    this->phone = phone;
}

Person::~Person() {}

string Person::getNationalId() const
{
    return nationalId;
}

string Person::getFullName() const
{
    return fullName;
}

string Person::getPhone() const
{
    return phone;
}

void Person::setNationalId(const string& nationalId)
{
    this->nationalId = nationalId;
}

void Person::setFullName(const string& fullName)
{
    this->fullName = fullName;
}

void Person::setPhone(const string& phone)
{
    this->phone = phone;
}
