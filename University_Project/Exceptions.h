#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>

class StudentNotFoundException : public std::exception
{
public:
    const char* what() const noexcept override
    {
        return "Student not found.";
    }
};

class CourseNotFoundException : public std::exception
{
public:
    const char* what() const noexcept override
    {
        return "Course not found.";
    }
};

class DuplicateStudentException : public std::exception
{
public:
    const char* what() const noexcept override
    {
        return "Student already exists.";
    }
};

class DuplicateCourseException : public std::exception
{
public:
    const char* what() const noexcept override
    {
        return "Course already exists.";
    }
};

class CourseFullException : public std::exception
{
public:
    const char* what() const noexcept override
    {
        return "Course is full.";
    }
};

class AlreadyRegisteredException : public std::exception
{
public:
    const char* what() const noexcept override
    {
        return "Student is already registered in this course.";
    }
};

class NotRegisteredException : public std::exception
{
public:
    const char* what() const noexcept override
    {
        return "Student is not registered in this course.";
    }
};

#endif