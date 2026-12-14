#ifndef UNIVERSITYERROR_H
#define UNIVERSITYERROR_H

#include <string>

class UniversityError
{

    private:
    std::string message;


    public:
    UniversityError(const std::string& message);

    std::string getMessage() const;
};

#endif