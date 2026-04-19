#include "RegistrationSystem.h"
#include "Course.h"
#include "Student.h"
#include "Exceptions.h"
#include <vector>
#include <iostream>
#include <limits>
#include <fstream>
#include <sstream>

RegistrationSystem::RegistrationSystem() {}

int RegistrationSystem::findStudentIndex(int studentId) const
{
    for (int i = 0; i < students.size(); i++)
    {
        if (students[i].getStudentId() == studentId)
        {
            return i;
        }
    }
    return -1;
}

int RegistrationSystem::findCourseIndex(const std::string &courseCode) const
{
    for (int i = 0; i < courses.size(); i++)
    {
        if (courses[i].getCourseCode() == courseCode)
        {
            return i;
        }
    }
    return -1;
}

void RegistrationSystem::addStudent(const Student &student)
{
    if (findStudentIndex(student.getStudentId()) != -1)
    {
        throw DuplicateStudentException();
    }
    students.push_back(student);
    std::cout << "Student Added Successfully" << std::endl;
}

void RegistrationSystem::addCourse(const Course &course)
{
    if (findCourseIndex(course.getCourseCode()) != -1)
    {
        throw DuplicateCourseException();
    }
    courses.push_back(course);
    std::cout << "Course added successfully." << std::endl;
}

void RegistrationSystem::registerStudentInCourse(int studentId, const std::string &courseCode)
{
    int studentIndex = findStudentIndex(studentId);
    int courseIndex = findCourseIndex(courseCode);

    if (studentIndex == -1)
    {
        throw StudentNotFoundException();
    }

    if (courseIndex == -1)
    {
        throw CourseNotFoundException();
    }

    if (students[studentIndex].isRegistered(courseCode))
    {
        throw AlreadyRegisteredException();
    }

    if (!courses[courseIndex].hasCapacity())
    {
        throw CourseFullException();
    }
    students[studentIndex].addCourse(courseCode);
    courses[courseIndex].incrementEnrolled();

    std::cout << "Student Registered Successfully" << std::endl;
}

void RegistrationSystem::dropStudentFromCourse(int studentId, const std::string &courseCode)
{
    int studentIndex = findStudentIndex(studentId);
    int courseIndex = findCourseIndex(courseCode);

    if (studentIndex == -1)
    {
        throw StudentNotFoundException();
    }

    if (courseIndex == -1)
    {
        throw CourseNotFoundException();
    }

    if (!students[studentIndex].isRegistered(courseCode))
    {
        throw NotRegisteredException();
    }

    students[studentIndex].dropCourse(courseCode);
    courses[courseIndex].decrementEnrolled();

    std::cout << "Course Dropped Successfully" << std::endl;
}

void RegistrationSystem::displayAllStudents() const
{

    if (students.empty())
    {
        std::cout << "No Students Found" << std::endl;
        return;
    }

    for (int i = 0; i < students.size(); i++)
    {
        std::cout << "Student ID : " << students[i].getStudentId() << std::endl;
        std::cout << "Student Name: " << students[i].getStudentName() << std::endl;
        std::cout << "-----------------------------------------" << std::endl;
    }
}

void RegistrationSystem::displayAllCourses() const
{
    if (courses.empty())
    {
        std::cout << "No Courses Found" << std::endl;
    }
    for (int i = 0; i < courses.size(); i++)
    {
        courses[i].display();
        std::cout << "-----------------------" << std::endl;
    }
}

void RegistrationSystem::displayStudentCourses(int studentId) const
{
    int studentIndex = findStudentIndex(studentId);

    if (studentIndex == -1)
    {
        std::cout << "Student not found." << std::endl;
        return;
    }

    students[studentIndex].displayRegisteredCourses();
}

void RegistrationSystem::displayMenu() const
{
    std::cout << "\n=====University Course Registration System====== " << std::endl;
    std::cout << "1. Add Student " << std::endl;
    std::cout << "2. Add Course " << std::endl;
    std::cout << "3. Registers Student in Course " << std::endl;
    std::cout << "4. Drop Student From Course " << std::endl;
    std::cout << "5. Display All Students " << std::endl;
    std::cout << "6. Display All Courses " << std::endl;
    std::cout << "7. Display Student Courses " << std::endl;
    std::cout << "8. Save Data to File" << std::endl;
    std::cout << "9. Load Data from File" << std::endl;
    std::cout << "0. Exit " << std::endl;
    std::cout << " Enter Your Choice : ";
}

void RegistrationSystem::run()
{
    int choice;
    do
    {
        displayMenu();
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice)
        {
        case 1:
        {

            int id;
            std::string name;

            std::cout << "Enter Student ID" << std::endl;
            std::cin >> id;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Enter Student Name: " << std::endl;
            std::getline(std::cin, name);

            // Student students(id, name);
            // addStudent(students);
            try
            {
                Student student(id, name);
                addStudent(student);
            }
            catch (const std::exception &e)
            {
                std::cout << e.what() << std::endl;
            }
            break;
        }

        case 2:
        {
            std::string code;
            std::string name;
            std::string instructor;
            int credits, capacity;

            std::cout << "Enter Course Code: " << std::endl;
            std::getline(std::cin, code);

            std::cout << "Enter Course Name: " << std::endl;
            std::getline(std::cin, name);

            std::cout << "Enter Instructor Name: " << std::endl;
            std::getline(std::cin, instructor);

            std::cout << "Enter Credits Hour: " << std::endl;
            std::cin >> credits;

            std::cout << "Enter Course Capacity: " << std::endl;
            std::cin >> capacity;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            // Course courses(code, name, instructor, credits, capacity);
            // addCourse(courses);
            try
            {
                Course course(code, name, instructor, credits, capacity);
                addCourse(course);
            }
            catch (const std::exception &e)
            {
                std::cout << e.what() << std::endl;
            }
            break;
        }

        case 3:
        {
            int studentId;
            std::string courseCode;

            std::cout << "Enter Student ID: " << std::endl;
            std::cin >> studentId;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Enter Course Code " << std::endl;
            std::getline(std::cin, courseCode);
            // registerStudentInCourse(studentId, courseCode);
            try
            {
                registerStudentInCourse(studentId, courseCode);
            }
            catch (const std::exception &e)
            {
                std::cout << e.what() << std::endl;
            }
            break;
        }

        case 4:
        {
            int studentId;
            std::string courseCode;

            std::cout << "Enter Student Id " << std::endl;
            std::cin >> studentId;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Enter Course Code " << std::endl;
            std::getline(std::cin, courseCode);

            // dropStudentFromCourse(studentId, courseCode);
            try
            {
                dropStudentFromCourse(studentId, courseCode);
            }
            catch (const std::exception &e)
            {
                std::cout << e.what() << std::endl;
            }
            break;
        }

        case 5:
            displayAllStudents();
            break;

        case 6:
            displayAllCourses();
            break;

        case 7:
        {
            int studentId;
            std::cout << "Enter Student Id: ";
            std::cin >> studentId;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            displayStudentCourses(studentId);
            break;
        }

        case 8:
            saveToFile();
            break;

        case 9:
            loadFromFile();
            break;

        case 0:
            std::cout << "Exiting Program....." << std::endl;
            break;

        default:
            std::cout << "Invalid Choice. Please try again. " << std::endl;
        }
    } while (choice != 0);
}

void RegistrationSystem::saveToFile() const
{
    std::ofstream studentFile("students.txt");
    std::ofstream courseFile("courses.txt");

    if (!studentFile || !courseFile)
    {
        std::cout << "Error opening file for saving." << std::endl;
        return;
    }

    for (int i = 0; i < students.size(); i++)
    {
        studentFile << students[i].getStudentId() << "|";
        studentFile << students[i].getStudentName() << "|";

        std::vector<std::string> registered = students[i].getRegisteredCourses();

        for (int j = 0; j < registered.size(); j++)
        {
            studentFile << registered[j];

            if (j != registered.size() - 1)
            {
                studentFile << ",";
            }
        }

        studentFile << std::endl;
    }

    for (int i = 0; i < courses.size(); i++)
    {
        courseFile << courses[i].getCourseCode() << "|";
        courseFile << courses[i].getCourseName() << "|";
        courseFile << courses[i].getInstructor() << "|";
        courseFile << courses[i].getCreditHours() << "|";
        courseFile << courses[i].getCapacity() << std::endl;
    }

    studentFile.close();
    courseFile.close();

    std::cout << "Data saved successfully." << std::endl;
}

void RegistrationSystem::loadFromFile()
{
    std::ifstream studentFile("students.txt");
    std::ifstream courseFile("courses.txt");

    if (!studentFile || !courseFile)
    {
        std::cout << "Error opening file for loading." << std::endl;
        return;
    }

    students.clear();
    courses.clear();

    std::string line;

    while (std::getline(courseFile, line))
    {
        if (line.empty())
        {
            continue;
        }

        std::stringstream ss(line);
        std::string code, name, instructor, creditsStr, capacityStr;

        std::getline(ss, code, '|');
        std::getline(ss, name, '|');
        std::getline(ss, instructor, '|');
        std::getline(ss, creditsStr, '|');
        std::getline(ss, capacityStr, '|');

        int credits = std::stoi(creditsStr);
        int capacity = std::stoi(capacityStr);

        Course course(code, name, instructor, credits, capacity);
        courses.push_back(course);
    }

    while (std::getline(studentFile, line))
    {
        if (line.empty())
        {
            continue;
        }

        std::stringstream ss(line);
        std::string idStr, name, registeredStr;

        std::getline(ss, idStr, '|');
        std::getline(ss, name, '|');
        std::getline(ss, registeredStr);

        int id = std::stoi(idStr);

        Student student(id, name);

        if (!registeredStr.empty())
        {
            std::stringstream courseStream(registeredStr);
            std::string courseCode;

            while (std::getline(courseStream, courseCode, ','))
            {
                if (!courseCode.empty())
                {
                    student.addCourse(courseCode);

                    int courseIndex = findCourseIndex(courseCode);
                    if (courseIndex != -1)
                    {
                        courses[courseIndex].incrementEnrolled();
                    }
                }
            }
        }

        students.push_back(student);
    }

    studentFile.close();
    courseFile.close();

    std::cout << "Data loaded successfully." << std::endl;
}
