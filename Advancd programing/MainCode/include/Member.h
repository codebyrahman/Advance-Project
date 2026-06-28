#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include <vector>

class Member {
private:
    std::string memberID;
    std::string memberName;
    std::string email;
    std::string phone;
    std::vector<std::string> borrowedBooks;

public:
    Member();
    Member(const std::string &id, const std::string &name, const std::string &email, const std::string &phone);
    ~Member();

    std::string getMemberID() const;
    std::string getMemberName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    std::vector<std::string> getBorrowedBooks() const;
    int getBorrowedCount() const;

    void setMemberName(const std::string &name);
    void setEmail(const std::string &email);
    void setPhone(const std::string &phone);

    bool hasBorrowed(const std::string &bookID) const;
    void addBorrowedBook(const std::string &bookID);
    bool removeBorrowedBook(const std::string &bookID);

    void displayMember() const;
    void displayBorrowedBooks() const;
};

#endif
