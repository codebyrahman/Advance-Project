#include<iostream>
#include "Course.h"
using namespace std;

Course::Course(){courseCode = ""; courseName= "";instructor= "";creditHours= 0;capacity = 0; enrolled = 0;}

Course::Course(const std::string& code, const std::string& name,
               const std::string& instructor, int credits, int capacity)
{
    courseCode = code;
    courseName = name;
    this->instructor = instructor;
    creditHours = credits;
    this->capacity = capacity;
    enrolled = 0;       

}

std::string Course::getCourseCode() const
{
    return courseCode;
}

std::string Course::getCourseName()const
{
    return courseName;
}

std::string Course::getInstructor() const
{
    return instructor;
}

int Course::getCreditHours() const
{
    return creditHours;
}

int Course::getCapacity() const
{
    return capacity;
}

int Course::getEnrolled() const
{
    return enrolled;
}

void Course:: setCourseCode(const std::string& code)
{
    courseCode = code;
}

void Course::setCourseName(const std::string& name)
{
    courseName=name;
}

void Course::setInstructor(const std::string &instructor)
{
    this->instructor = instructor;
}

void Course::setCreditHours(int credits)
{
    creditHours=credits;
}

void Course::setCapacity(int capacity)
{
    this->capacity=capacity;
}

bool Course::hasCapacity() const
{
    return enrolled < capacity;
}

void Course::incrementEnrolled() 
{
    if(hasCapacity())
    {
        enrolled++;
    }

}

void Course::decrementEnrolled()
{
    if(enrolled > 0)
    {
        enrolled--;
    }
}

void Course::display() const
{
    std::cout<<"Course Code : "<<courseCode<<std::endl;
    std::cout<<"Course Name : "<<courseName<<std::endl;
    std::cout<<"Instructor : "<<instructor<<std::endl;
    std::cout<<"Credit hours "<<creditHours<<std::endl;
    std::cout<<"Capacity :  "<<capacity<<std::endl;
    std::cout<<"Enrolled : "<<enrolled<<std::endl;    
}

