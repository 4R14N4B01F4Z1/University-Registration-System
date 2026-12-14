#ifndef MAJOR_H
#define MAJOR_H

#include <string>

class Major 
{

    private:
    int code;
    std::string name;
    int capacity;
    int currentCount;


    public:
    // Constructor
    Major(int code, const std::string& name, int capacity);

    // Getters
    int getCode() const;
    std::string getName() const;
    int getCapacity() const;
    int getCurrentCount() const;

    // Capacity Management
    bool isFull() const;
    bool addStudent();
    void removeStudent();
    
    int getRemainingCapacity() const;
    
    bool isValidCode() const;

    bool isValid() const;

    Major();
};

#endif
