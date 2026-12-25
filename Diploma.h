#ifndef DIPLOMA_H
#define DIPLOMA_H

#include "Document.h"

class Diploma : public Document
{

    private:
    double average;
    int graduationYear;


    public:
    Diploma(double average, int graduationYear);

    double getAverage() const;
    int getGraduationYear() const;

    std::string getType() const override;
    std::string describe() const override;
    bool isValid(const Student& student) const override;

    Document* clone() const override;
};

#endif
