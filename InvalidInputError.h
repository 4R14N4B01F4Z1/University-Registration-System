#ifndef INVALIDINPUTERROR_H
#define INVALIDINPUTERROR_H

#include "UniversityError.h"

class InvalidInputError : public UniversityError
{
    public:
    InvalidInputError(const std::string& message);
};

#endif
