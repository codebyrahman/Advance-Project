#include "../include/Book.h"
#include <iostream>
#include <ctime>
using namespace std;

Book::Book() {
    bookID = "";
    title = "";
    author = "";
    genre = "";
    available = true;
    borrowedByID = "";
    borrowDate = "";
    dueDate = "";
}

Book::Book(const std::string &id, const std::string &t, const std::string &a, const std::string &g) {
    bookID = id;
    title = t;
    author = a;
    genre = g;
    available = true;
    borrowedByID = "";
    borrowDate = "";
    dueDate = "";
}

// Book::~Book() {}

std::string Book::getBookID() const       { return bookID; }
std::string Book::getTitle()  const       { return title; }
std::string Book::getAuthor()   const    { return author; }
std::string Book::getGenre()   const     { return genre; }
bool   Book::isAvailable()  const   { return available; }
std::string Book::getBorrowedByID() const { return borrowedByID; }
std::string Book::getBorrowDate()  const { return borrowDate; }
std::string Book::getDueDate()  const    { return dueDate; }

void Book::setTitle(const std::string &t)  { title = t; }
void Book::setAuthor(const std::string &a) { author = a; }
void Book::setGenre(const std::string &g)  { genre = g; }

void Book::borrowBook(const std::string& memberID, const std::string& bDate, const std::string& dDate) {
    available = false;
    borrowedByID = memberID;
    borrowDate = bDate;
    dueDate = dDate;
}

void Book::returnBook() {
    available = true;
    borrowedByID = "";
    borrowDate = "";
    dueDate = "";
}

double Book::calculateFine() const {
    if (available == true || dueDate == "") {
        return 0.0;
    }

    time_t now = time(0);
    tm* today = localtime(&now);

    int dd   = stoi(dueDate.substr(0, 2));
    int mm   = stoi(dueDate.substr(3, 2));
    int yyyy = stoi(dueDate.substr(6, 4));

    tm dueStruct = {};
    dueStruct.tm_mday = dd;
    dueStruct.tm_mon  = mm - 1;
    dueStruct.tm_year = yyyy - 1900;

    time_t dueTime   = mktime(&dueStruct);
    time_t todayTime = mktime(today);

    double seconds = difftime(todayTime, dueTime);
    int daysLate = (int)(seconds / 86400);

    if (daysLate <= 0) {
        return 0.0;
    }

    return daysLate * 5 ;
}

void Book::displayBook() const {
    cout << "  Book ID  : " << bookID << endl;
    cout << "  Title    : " << title << endl;
    cout << "  Author   : " << author << endl;
    cout << "  Genre    : " << genre << endl;

    if (available == true) {
        cout << "  Status   : Available" << endl;
    } else {
        cout << "  Status      : Borrowed" << endl;
        cout << "  Borrowed By : " << borrowedByID << endl;
        cout << "  Due Date    : " << dueDate << endl;

            double fine = calculateFine();
        if (fine > 0) {
        cout << "  Fine     : " << fine << " TRY" << endl;     
                      }
    }
}
