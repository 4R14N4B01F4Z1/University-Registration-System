
#include "UniversitySystem.h"
#include "UniversityError.h"

using namespace std;

// Constructor
UniversitySystem::UniversitySystem()
{

    studentCount = 0;
    sectionCount = 0;

    majors[0] = Major(11, "Computer Engineering", 40);
    majors[1] = Major(12, "Electrical Engineering", 40);
    majors[2] = Major(13, "Mechanical Engineering", 30);
}

// Find Major
Major* UniversitySystem::findMajorByCode(int majorCode)
{
    for (int i = 0; i < 3; i++)
    {
        if (majors[i].getCode() == majorCode)
        {
            return &majors[i];
        }
    }

    return nullptr;
}

// Find Student
Student* UniversitySystem::findStudentByNationalId(
    const string& nationalId
) {

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].getNationalId() == nationalId)
        {
            return &students[i];
        }
    }

    return nullptr;
}

// Register Student
void UniversitySystem::registerStudent(
    const Student& student
) {

    // Check Maximum Students
    if (studentCount >= 100)
    {
        throw UniversityError("University capacity is full");
    }

    // Check Duplicate National ID
    if (findStudentByNationalId(student.getNationalId()) != nullptr)
    {
        throw UniversityError("Duplicate National ID");
    }

    // Validate Student
    student.validateOrThrow();

    // Find Major
    Major* major = findMajorByCode(student.getMajorCode());

    if (major == nullptr)
    {
        throw UniversityError("Major not found");
    }

    // Check Major Capacity
    if (!major->addStudent())
    {
        throw UniversityError("Major capacity is full");
    }

    // Add Student
    students[studentCount] = student;
    studentCount++;
}

void UniversitySystem::confirmStudent(const string& nationalId)
{
    Student* student = findStudentByNationalId(nationalId);

    if (student == nullptr)
    {
        throw UniversityError("Student not found");
    }

    student->confirm();
}

void UniversitySystem::rejectStudent(const string& nationalId)
{
    Student* student = findStudentByNationalId(nationalId);

    if (student == nullptr)
    {
        throw UniversityError("Student not found");
    }

    student->reject();

    Major* major = findMajorByCode(student->getMajorCode());

    if (major != nullptr)
    {
        major->removeStudent();
    }
}

// Get Student Count
int UniversitySystem::getStudentCount() const
{
    return studentCount;
}

// Get Section Count
int UniversitySystem::getSectionCount() const
{
    return sectionCount;
}


const Student* UniversitySystem::findStudent(
    const string& nationalId
) const
{
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].getNationalId() == nationalId)
        {
            return &students[i];
        }
    }

    return nullptr;
}

void UniversitySystem::printStudents(ostream& out) const
{
    for (int i = 0; i < studentCount; i++)
    {
        out << students[i] << '\n';
    }
}

void UniversitySystem::printMajorReports(ostream& out) const
{
    for (int i = 0; i < 3; i++)
    {
        int confirmedCount = 0;
        int rankSum = 0;
        int bestRank = 0;

        for (int j = 0; j < studentCount; j++)
        {
            if (students[j].getMajorCode() == majors[i].getCode() &&
                students[j].getStatus() == Status::Confirmed)
            {

                confirmedCount++;
                rankSum += students[j].getRank();

                if (bestRank == 0 || students[j].getRank() < bestRank)
                    {
                    bestRank = students[j].getRank();
                    }
            }
        }

        out << "\nMajor: " << majors[i].getName() << '\n';
        out << "Confirmed Students: " << confirmedCount << '\n';

        if (confirmedCount > 0)
        {
            double averageRank =
                static_cast<double>(rankSum) / confirmedCount;

            out << "Average Rank: " << averageRank << '\n';
            out << "Best Rank: " << bestRank << '\n';
        }
        else
        {
            out << "Average Rank: 0\n";
            out << "Best Rank: 0\n";
        }
    }
}


void UniversitySystem::groupStudents()
{
    sectionCount = 0;

    for (int m = 0; m < 3; m++)
    {

        Student sortedStudents[100];
        int count = 0;

        // Collect confirmed students of this major
        for (int i = 0; i < studentCount; i++)
        {
            if (students[i].getMajorCode() == majors[m].getCode() &&
                students[i].getStatus() == Status::Confirmed)
            {

                sortedStudents[count] = students[i];
                count++;
            }
        }

        // Sort students by rank (ascending)
        for (int i = 0; i < count - 1; i++)
        {
            for (int j = 0; j < count - i - 1; j++)
            {
                if (sortedStudents[j + 1] < sortedStudents[j])
                {
                    Student temp = sortedStudents[j];
                    sortedStudents[j] = sortedStudents[j + 1];
                    sortedStudents[j + 1] = temp;
                }
            }
        }

        // Calculate required sections
        int groupsNeeded = (count + 19) / 20;

        if (groupsNeeded == 0)
        {
            continue;
        }

        int baseIndex = sectionCount;

        // Create sections
        for (int i = 0; i < groupsNeeded; i++)
        {
            sections[sectionCount] =
                Section(sectionCount + 1, majors[m].getCode());

            sectionCount++;
        }

        // Distribute students in round-robin order
        for (int i = 0; i < count; i++)
        {
            int targetSection = baseIndex + (i % groupsNeeded);
            sections[targetSection] += sortedStudents[i];
        }
    }
}

