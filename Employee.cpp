
#include "Employee.h"

using namespace std;

Employee::Employee() : Person()
{
    employeeCode = "";
}

Employee::Employee(
    const string& nationalId,
    const string& fullName,
    const string& phone,
    const string& employeeCode
) : Person(nationalId, fullName, phone) 
{
    this->employeeCode = employeeCode;
}

string Employee::getEmployeeCode() const
{
    return employeeCode;
}

bool Employee::authenticate(
    const string& code,
    const string& password
) const {
    return code == employeeCode && password == "admin";
}

string Employee::getRole() const
{
    return "Employee";
}
