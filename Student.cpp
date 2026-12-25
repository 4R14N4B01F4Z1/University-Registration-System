#include "Student.h"
#include "Document.h"
#include "UniversityError.h"

#include <iostream>

using namespace std;

int Student::serialCounters[3] = {0, 0, 0};

// Default Constructor
Student::Student() : Person()
{
    gender = Gender::Male;
    rank = 0;
    majorCode = 0;
    status = Status::Registered;
    studentId = "";
    wantsDorm = false;

    docs[0] = nullptr;
    docs[1] = nullptr;
}

// Parameterized Constructor
Student::Student(
    const string& nationalId,
    const string& fullName,
    Gender gender,
    const string& phone,
    int rank,
    int majorCode,
    bool wantsDorm
) : Person(nationalId, fullName, phone) {

    this->gender = gender;
    this->rank = rank;
    this->majorCode = majorCode;
    this->status = Status::Registered;
    this->studentId = "";
    this->wantsDorm = wantsDorm;

    docs[0] = nullptr;
    docs[1] = nullptr;
}

// Copy Constructor
Student::Student(const Student& other)
    : Person(other) {

    gender = other.gender;
    rank = other.rank;
    majorCode = other.majorCode;
    status = other.status;
    studentId = other.studentId;
    wantsDorm = other.wantsDorm;

    docs[0] = nullptr;
    docs[1] = nullptr;

    try
    {
        for (int i = 0; i < 2; i++)
        {
            if (other.docs[i] != nullptr)
            {
                docs[i] = other.docs[i]->clone();
            }
        }
    }
    catch (...)
    {
        delete docs[0];
        delete docs[1];
        throw;
    }
}

// Assignment Operator
Student& Student::operator=(const Student& other)
{

    if (this == &other)
    {
        return *this;
    }

    Document* newDocs[2] = {nullptr, nullptr};

    try {
        for (int i = 0; i < 2; i++)
        {
            if (other.docs[i] != nullptr)
            {
                newDocs[i] = other.docs[i]->clone();
            }
        }
    }
    catch (...)
    {
        delete newDocs[0];
        delete newDocs[1];
        throw;
    }

    delete docs[0];
    delete docs[1];

    docs[0] = newDocs[0];
    docs[1] = newDocs[1];

    setNationalId(other.getNationalId());
    setFullName(other.getFullName());
    setPhone(other.getPhone());

    gender = other.gender;
    rank = other.rank;
    majorCode = other.majorCode;
    status = other.status;
    studentId = other.studentId;
    wantsDorm = other.wantsDorm;

    return *this;
}

// Destructor
Student::~Student()
{
    delete docs[0];
    delete docs[1];
}

// Getters
Gender Student::getGender() const
{
    return gender;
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

bool Student::getWantsDorm() const
{
    return wantsDorm;
}

// Setters
void Student::setGender(Gender gender)
{
    this->gender = gender;
}

void Student::setRank(int rank)
{
    this->rank = rank;
}

void Student::setMajorCode(int majorCode)
{
    this->majorCode = majorCode;
}

void Student::setWantsDorm(bool wantsDorm)
{
    this->wantsDorm = wantsDorm;
}

// Document Management
void Student::setDocument(int index, Document* document)
{

    if (index < 0 || index >= 2)
    {
        throw UniversityError("Invalid document index");
    }

    if (docs[index] == document)
    {
        return;
    }

    delete docs[index];
    docs[index] = document;
}

Document* Student::getDocument(int index) const
{

    if (index < 0 || index >= 2)
    {
        throw UniversityError("Invalid document index");
    }

    return docs[index];
}

bool Student::hasValidDocuments() const
{

    for (int i = 0; i < 2; i++)
    {

        if (docs[i] == nullptr ||
            !docs[i]->isValid(*this))
        {
            return false;
        }
    }

    return true;
}

// Operator ==
bool Student::operator==(const Student& other) const
{
    return getNationalId() == other.getNationalId();
}

// Operator <
bool Student::operator<(const Student& other) const
{
    return rank < other.rank;
}

// Operator <<
ostream& operator<<(ostream& out, const Student& student)
{

    out << "Student ID: " << student.getStudentId()
        << " | Name: " << student.getFullName()
        << " | National ID: " << student.getNationalId()
        << " | Gender: "
        << (student.getGender() == Gender::Male ? "Male" : "Female")
        << " | Phone: " << student.getPhone()
        << " | Rank: " << student.getRank()
        << " | Major Code: " << student.getMajorCode()
        << " | Status: ";

    if (student.getStatus() == Status::Registered)
    {
        out << "Registered";
    }
    else if (student.getStatus() == Status::Confirmed)
    {
        out << "Confirmed";
    }
    else
    {
        out << "Rejected";
    }

    out << " | Wants Dorm: "
        << (student.getWantsDorm() ? "Yes" : "No");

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

// Validation
bool Student::isValidNationalId() const
{

    string id = getNationalId();

    if (id.length() != 10)
    {
        return false;
    }

    for (char c : id)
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

    string p = getPhone();

    if (p.length() != 11)
    {
        return false;
    }

    if (p[0] != '0' || p[1] != '9')
    {
        return false;
    }

    for (char c : p)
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

    string name = getFullName();

    return !name.empty() &&
           name.find(',') == string::npos;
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

    string errorMessage;

    if (!validate(errorMessage))
    {
        throw UniversityError(errorMessage);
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

    if (!hasValidDocuments())
    {
        throw UniversityError(
            "Student documents are incomplete or invalid"
        );
    }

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

// Role
string Student::getRole() const
{
    return "Student";
}
