
#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>
#include "Person.h"

class Document;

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

class Student : public Person
{

    private:
    Gender gender;
    int rank;
    int majorCode;
    Status status;
    std::string studentId;
    bool wantsDorm;

    static int serialCounters[3];

    Document* docs[2];

    void generateStudentId();


    public:
    Student();

    Student(
        const std::string& nationalId,
        const std::string& fullName,
        Gender gender,
        const std::string& phone,
        int rank,
        int majorCode,
        bool wantsDorm = false
    );

    // Rule of Three
    Student(const Student& other);
    Student& operator=(const Student& other);
    ~Student();

    // Getters
    Gender getGender() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStudentId() const;
    bool getWantsDorm() const;

    // Setters
    void setGender(Gender gender);
    void setRank(int rank);
    void setMajorCode(int majorCode);
    void setWantsDorm(bool wantsDorm);

    // Documents
    void setDocument(int index, Document* document);
    Document* getDocument(int index) const;
    bool hasValidDocuments() const;

    // Operators
    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(
        std::ostream& out,
        const Student& student
    );

    // Validation
    bool isValidNationalId() const;
    bool isValidPhone() const;
    bool isValidFullName() const;
    bool isValidRank() const;
    bool isValidMajorCode() const;
    bool isValidGender() const;
    bool isValid() const;

    bool validate(std::string& errorMessage) const;
    void validateOrThrow() const;

    // Status Management
    void confirm();
    void reject();

    std::string getRole() const override;
};

#endif
