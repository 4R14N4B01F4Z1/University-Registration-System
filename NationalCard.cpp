
#include "NationalCard.h"
#include "Student.h"

using namespace std;

NationalCard::NationalCard(const string& cardNumber) {
    this->cardNumber = cardNumber;
}

string NationalCard::getCardNumber() const
{
    return cardNumber;
}

string NationalCard::getType() const
{
    return "National Card";
}

string NationalCard::describe() const
{
    return "National Card Number: " + cardNumber;
}

bool NationalCard::isValid(const Student& student) const
{
    if (cardNumber.length() != 10)
    {
        return false;
    }

    for (char c : cardNumber)
    {
        if (c < '0' || c > '9')
        {
            return false;
        }
    }

    return cardNumber == student.getNationalId();
}

Document* NationalCard::clone() const
{
    return new NationalCard(*this);
}
