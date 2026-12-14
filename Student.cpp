
#include "Student.h"
#include "UniversityError.h"

#include <iostream>
#include <sstream>
#include <iomanip>


using namespace std;

// Static counters for each major
int Student::serialCounters[3] = {0, 0, 0};

// Default Constructor
Student::Student()
{
    nationalId = "";
    fullName = "";
    gender = Gender::Male;
    phone = "";
    rank = 0;
    majorCode = 0;
    status = Status::Registered;
    studentId = "";
}

// Parameterized Constructor
Student::Student(
    const string& nationalId,
    const string& fullName,
    Gender gender,
    const string& phone,
    int rank,
    int majorCode
) {
    this->nationalId = nationalId;
    this->fullName = fullName;
    this->gender = gender;
    this->phone = phone;
    this->rank = rank;
    this->majorCode = majorCode;
    this->status = Status::Registered;
    this->studentId = "";
}

// Getter Functions
string Student::getNationalId() const
{
    return nationalId;
}

string Student::getFullName() const
{
    return fullName;
}

Gender Student::getGender() const
{
    return gender;
}

string Student::getPhone() const
{
    return phone;
}

int Student::getRank() const
{
    return rank;
}

int Student::getMajorCode() const
{
    return majorCode;
}

Status Student::getStatus() const
{
    return status;
}

string Student::getStudentId() const
{
    return studentId;
}

// Setter Functions
void Student::setNationalId(const string& nationalId)
{
    this->nationalId = nationalId;
}

void Student::setFullName(const string& fullName)
{
    this->fullName = fullName;
}

void Student::setGender(Gender gender)
{
    this->gender = gender;
}

void Student::setPhone(const string& phone)
{
    this->phone = phone;
}

void Student::setRank(int rank)
{
    this->rank = rank;
}

void Student::setMajorCode(int majorCode)
{
    this->majorCode = majorCode;
}



// Operator ==
// Compare students by national ID
bool Student::operator==(const Student& other) const
{
    return nationalId == other.nationalId;
}

// Operator <
// Compare students by entrance exam rank
bool Student::operator<(const Student& other) const
{
    return rank < other.rank;
}

// Operator <<
ostream& operator<<(ostream& out, const Student& student)
{
    out << "Student ID: " << student.studentId
        << " | Name: " << student.fullName
        << " | National ID: " << student.nationalId
        << " | Gender: "
        << (student.gender == Gender::Male ? "Male" : "Female")
        << " | Phone: " << student.phone
        << " | Rank: " << student.rank
        << " | Major Code: " << student.majorCode
        << " | Status: ";

    
        if (student.status == Status::Registered)
        {
            out << "Registered";
        } 
    
        else if (student.status == Status::Confirmed)
        {
            out << "Confirmed";
        }
    
        else
        {
            out << "Rejected";
        }
        return out;
}

// Generate Student ID

void Student::generateStudentId()
{

    int index = majorCode - 11;

    if (index < 0 || index > 2)
    {
        return;
    }

    if (studentId != "")
    {
        return;
    }

    serialCounters[index]++;

    string number = to_string(serialCounters[index]);

    while (number.length() < 3)
    {
        number = "0" + number;
    }

    studentId = "405" + to_string(majorCode) + number;
}


bool Student::isValidNationalId() const
{
    if (nationalId.length() != 10)
    {
        return false;
    }

    for (char c : nationalId)
    {
        if (c < '0' || c > '9')
        {
            return false;
        }
    }
    return true;
}

bool Student::isValidPhone() const
{
    if (phone.length() != 11)
    {
        return false;
    }

    if (phone[0] != '0' || phone[1] != '9')
    {
        return false;
    }

    for (char c : phone)
    {
        if (c < '0' || c > '9')
        {
            return false;
        }
    }

    return true;
}

bool Student::isValidFullName() const
{
    if (fullName.empty())
    {
        return false;
    }

    if (fullName.find(',') != string::npos)
    {
        return false;
    }

    return true;
}

bool Student::isValidRank() const
{
    return rank > 0;
}

bool Student::isValidMajorCode() const
{

    return majorCode == 11 ||
           majorCode == 12 ||
           majorCode == 13;
}


bool Student::isValidGender() const
{
    return gender == Gender::Male ||
           gender == Gender::Female;
}


bool Student::isValid() const
{

    return isValidNationalId() &&
           isValidPhone() &&
           isValidFullName() &&
           isValidRank() &&
           isValidMajorCode() &&
           isValidGender();
}


bool Student::validate(string& errorMessage) const
{

    if (!isValidNationalId())
    {
        errorMessage = "Invalid National ID";
        return false;
    }

    if (!isValidPhone())
    {
        errorMessage = "Invalid Phone Number";
        return false;
    }

    if (!isValidFullName())
    {
        errorMessage = "Invalid Full Name";
        return false;
    }

    if (!isValidRank())
    {
        errorMessage = "Invalid Rank";
        return false;
    }

    if (!isValidMajorCode())
    {
        errorMessage = "Invalid Major Code";
        return false;
    }

    if (!isValidGender())
    {
        errorMessage = "Invalid Gender";
        return false;
    }

    errorMessage = "";
    return true;
}


void Student::validateOrThrow() const
{
    if (!isValidNationalId())
    {
        throw UniversityError("Invalid National ID");
    }

    if (!isValidPhone())
    {
        throw UniversityError("Invalid Phone Number");
    }

    if (!isValidFullName())
    {
        throw UniversityError("Invalid Full Name");
    }

    if (!isValidRank())
    {
        throw UniversityError("Invalid Rank");
    }

    if (!isValidMajorCode())
    {
        throw UniversityError("Invalid Major Code");
    }

    if (!isValidGender())
    {
        throw UniversityError("Invalid Gender");
    }
}


// Confirm Student
void Student::confirm()
{

    if (status != Status::Registered)
    {
        throw UniversityError("Student cannot be confirmed");
    }

    validateOrThrow();

    generateStudentId();

    status = Status::Confirmed;
}

// Reject Student
void Student::reject()
{
    if (status == Status::Rejected)
    {
        throw UniversityError("Student is already rejected");
    }
    status = Status::Rejected;
}
