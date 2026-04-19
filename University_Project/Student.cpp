#include "Student.h"
#include<iostream>
#include<string>
#include<vector>

Student::Student(){studentId = 0; studentName ="";}

Student::Student(int Id, const std::string &name)
{
    studentId = Id;
    studentName = name;
}

int Student::getStudentId() const
{
    return studentId;
}

std::string Student::getStudentName() const
{
    return studentName;
}

std::vector<std::string> Student::getRegisteredCourses() const
{
    return registeredCourses;
}

void Student::setStudentId(int Id)
{
    studentId=Id;
}

void Student::setStudentName(const std::string &name)
{
    studentName=name;
}

bool Student::isRegistered(const std::string &courseCode) const
{
    for(int i = 0; i<registeredCourses.size();i++)
    {
        if(registeredCourses[i] == courseCode)
        {
            return true;
        }
    }
    return false;

}

void Student::addCourse(const std::string &courseCode)
{
    if(!isRegistered(courseCode))
    {
        registeredCourses.push_back(courseCode);
    }
    
}

void Student::dropCourse(const std::string &courseCode)
{
    for(int i = 0;i<registeredCourses.size();i++)
    {
        if(registeredCourses[i]==courseCode)
        {
            registeredCourses.erase(registeredCourses.begin() + i);
            break;
        }
    }
}

void Student::displayRegisteredCourses() const
{
    if(registeredCourses.empty())
    {
        std::cout<<"No Registered Courses."<<std::endl;
        return;
    }
    std::cout<<"Registered Courses For "<<studentName<<" : "<<std::endl;
    for(int i = 0;i<registeredCourses.size();i++)
    {
        std::cout<<i+1<<" "<<registeredCourses[i]<<std::endl;
    }
}