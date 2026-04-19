#ifndef STUDENT_H
#define STUDENT_H
#include<vector>
#include<string>
#include "Course.h"

class Student
{
    private:
    int studentId;
    std::string studentName;
    std::vector<std::string> registeredCourses;

    public:
    Student();
    Student(int Id, const std::string &name);
    int getStudentId() const;
    std::string getStudentName() const;
    std::vector<std::string> getRegisteredCourses() const;
    void setStudentId(int Id);
    void setStudentName(const std::string &name);
    bool isRegistered(const std::string& courseCode) const;
    void addCourse(const std::string& courseCode);
    void dropCourse(const std::string& courseCode);
    void displayRegisteredCourses() const;
};

#endif