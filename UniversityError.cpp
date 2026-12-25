#include "UniversityError.h"

using namespace std;

UniversityError::UniversityError(const string& message) {
    this->message = message;
}

UniversityError::~UniversityError() {
}

string UniversityError::getMessage() const {
    return message;
}
