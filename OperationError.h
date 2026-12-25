#ifndef OPERATIONERROR_H
#define OPERATIONERROR_H

#include "UniversityError.h"

class OperationError : public UniversityError
{
    public:
    OperationError(const std::string& message);
};

#endif
