#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "Person.h"

class Employee : public Person
{

    private:
    std::string employeeCode;


    public:
    Employee();

    Employee(
        const std::string& nationalId,
        const std::string& fullName,
        const std::string& phone,
        const std::string& employeeCode
    );

    std::string getEmployeeCode() const;

    bool authenticate(
        const std::string& code,
        const std::string& password
    ) const;

    std::string getRole() const override;
};

#endif
