#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Member.h"
#include <vector>
#include <string>

class Library {
private:
    std::string libraryName;
    std::vector<Book> books;
    std::vector<Member> members;

    int findBook(const std::string &bookID) const;
    int findMember(const std::string &memberID) const;
    std::string getToday() const;
    std::string getDueDate() ;
    void saveTransaction(const std::string &msg);

public:
    Library();
    Library(const std::string &name);
    ~Library();

    void addBook(const Book &b);
    void removeBook(const std::string &bookID);
    void updateBook(std::string &bookID);
    void showAllBooks() const;
    void showAvailableBooks() const;

    void addMember(const Member &m);
    void removeMember(std::string memberID);
    void showAllMembers() const;
    void showMemberBooks(const std::string &memberID) const;

    void borrowBook(const std::string &memberID , const std::string &bookID);
    void returnBook(const std::string &memberID, const std::string &bookID);

    void searchByBookID(const std::string &bookID) const;
    void searchByTitle(const std::string &title) const;
    void searchByMemberID(const std::string &memberID) const;

    void showOverdueBooks() const;
    void showTransactions() const;

    void saveBooks() const;
    void loadBooks();
    void saveMembers() const;
    void loadMembers();
    void saveAll() const;
    void loadAll();
};

#endif
