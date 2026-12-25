#include "NotFoundError.h"

using namespace std;

NotFoundError::NotFoundError(const string& message)
    : UniversityError(message) {
}
