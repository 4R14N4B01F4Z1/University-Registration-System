
#ifndef NATIONALCARD_H
#define NATIONALCARD_H

#include "Document.h"

class NationalCard : public Document
{

    private:
    std::string cardNumber;


    public:
    NationalCard(const std::string& cardNumber);

    std::string getCardNumber() const;

    std::string getType() const override;
    std::string describe() const override;
    bool isValid(const Student& student) const override;

    Document* clone() const override;
};

#endif
