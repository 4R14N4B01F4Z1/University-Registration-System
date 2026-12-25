#ifndef NOTFOUNDERROR_H
#define NOTFOUNDERROR_H

#include "UniversityError.h"

class NotFoundError : public UniversityError
{
    public:
    NotFoundError(const std::string& message);
};

#endif
