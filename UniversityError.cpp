#include "UniversityError.h"

using namespace std;

// Constructor
UniversityError::UniversityError(const string& message)
{
    this->message = message;
}

// Getter
string UniversityError::getMessage() const
{
    return message;
}
