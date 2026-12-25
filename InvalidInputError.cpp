#include "InvalidInputError.h"

using namespace std;

InvalidInputError::InvalidInputError(const string& message)
    : UniversityError(message) {
}
