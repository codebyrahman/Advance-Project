#include "../include/Member.h"
#include <iostream>

Member::Member() {
    memberID = "";
    memberName = "";
    email = "";
    phone = "";
}

Member::Member(const std::string &id,const std::string &name,const std::string &mail,const std::string &ph) {
    memberID = id;
    memberName = name;
    email = mail;
    phone = ph;
}

Member::~Member() {}

std::string Member::getMemberID() const  { return memberID; }
std::string Member::getMemberName() const { return memberName; }
std::string Member::getEmail()  const    { return email; }
std::string Member::getPhone()  const    { return phone; }

std::vector<std::string> Member::getBorrowedBooks() const {
    return borrowedBooks;
}

int Member::getBorrowedCount()const {
    return borrowedBooks.size();
}

void Member::setMemberName(const std::string &name) { memberName = name; }
void Member::setEmail(const std::string &mail)      { email = mail; }
void Member::setPhone(const std::string &ph)        { phone = ph; }

bool Member::hasBorrowed(const std::string &bookID) const {
    for (int i = 0; i < borrowedBooks.size(); i++) {
        if (borrowedBooks[i] == bookID) {
            return true;
        }
    }
    return false;
}

void Member::addBorrowedBook(const std::string &bookID) {
    borrowedBooks.push_back(bookID);
}

bool Member::removeBorrowedBook(const std::string &bookID) {
    for (int i = 0; i < borrowedBooks.size(); i++) {
        if (borrowedBooks[i] == bookID) {
            borrowedBooks.erase(borrowedBooks.begin() + i);
            return true;
        }
    }
    return false;
}

void Member::displayMember() const {
    std::cout << "  Member ID : " << memberID << std::endl;
    std::cout << "  Name      : " << memberName << std::endl;
    std::cout << "  Email     : " << email << std::endl;
    std::cout << "  Phone     : " << phone << std::endl;
    std::cout << "  Books Out : " << borrowedBooks.size() << std::endl;
}

void Member::displayBorrowedBooks() const {
    if (borrowedBooks.size() == 0) {
        std::cout << "  No books currently borrowed." << std::endl;
    } else {
        for (int i = 0; i < borrowedBooks.size(); i++) {
            std::cout << "  " << (i + 1) << ". " << borrowedBooks[i] << std::endl;
        }
    }
}
