#ifndef REGISTRATIONSYSTEM_H
#define REGISTRATIONSYSTEM_H
#include<vector>
#include<string>
#include "Course.h"
#include "Student.h"

class RegistrationSystem
{
    private:
    std::vector<Student> students;
    std::vector<Course> courses;

    int findStudentIndex(int studentId) const;
    int findCourseIndex(const std::string &courseCode) const;

    public:
    RegistrationSystem();

    void addStudent(const Student &student);
    void addCourse(const Course &course);

    void registerStudentInCourse(int studentId, const std::string& courseCode);
    void dropStudentFromCourse(int studentId, const std::string& courseCode);

    void displayAllStudents() const;
    void displayAllCourses() const;
    void displayStudentCourses(int studentId) const;

    void saveToFile() const;
    void loadFromFile();

    void displayMenu() const;
    void run();

};


#endif