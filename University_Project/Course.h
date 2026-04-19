#ifndef COURSE_H
#define COURSE_H

#include <string>

class Course
{
private:
    std::string courseCode;
    std::string courseName;
    std::string instructor;
    int creditHours;
    int capacity;
    int enrolled;

public:
    Course();
    Course(const std::string& code, const std::string& name,
           const std::string& instructor, int credits, int capacity);

    std::string getCourseCode() const;
    std::string getCourseName() const;
    std::string getInstructor() const;
    int getCreditHours() const;
    int getCapacity() const;
    int getEnrolled() const;

    void setCourseCode(const std::string& code);
    void setCourseName(const std::string& name);
    void setInstructor(const std::string& instructor);
    void setCreditHours(int credits);
    void setCapacity(int capacity);

    bool hasCapacity() const;
    void incrementEnrolled();
    void decrementEnrolled();
    void display() const;
};

#endif