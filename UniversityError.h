#ifndef UNIVERSITYERROR_H
#define UNIVERSITYERROR_H

#include <string>

class UniversityError
{
    private:
    std::string message;

    public:
    UniversityError(const std::string& message);

    virtual ~UniversityError();

    std::string getMessage() const;
};

#endif
