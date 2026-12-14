
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

enum class Gender
{
    Male,
    Female
};

enum class Status
{
    Registered,
    Confirmed,
    Rejected
};

class Student
{

    private:
    std::string nationalId;
    std::string fullName;
    Gender gender;
    std::string phone;
    int rank;
    int majorCode;
    Status status;
    std::string studentId;

    static int serialCounters[3];

    void generateStudentId();

    public:
    
    // Constructors
    Student();

    Student(
        const std::string& nationalId,
        const std::string& fullName,
        Gender gender,
        const std::string& phone,
        int rank,
        int majorCode
    );

    // Getters
    std::string getNationalId() const;
    std::string getFullName() const;
    Gender getGender() const;
    std::string getPhone() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStudentId() const;

    // Setters
    void setNationalId(const std::string& nationalId);
    void setFullName(const std::string& fullName);
    void setGender(Gender gender);
    void setPhone(const std::string& phone);
    void setRank(int rank);
    void setMajorCode(int majorCode);

    // Operator Overloading
    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(
        std::ostream& out,
        const Student& student
    );
    

    bool isValidNationalId() const;
    bool isValidPhone() const;
    bool isValidFullName() const;
    bool isValidRank() const;
    bool isValidMajorCode() const;

    bool isValid() const;

    bool isValidGender() const;

    bool validate(std::string& errorMessage) const;

    void validateOrThrow() const;

    void confirm();
    void reject();
};

#endif
