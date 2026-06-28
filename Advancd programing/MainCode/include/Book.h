#ifndef BOOK_H
#define BOOK_H
#include<string>


class Book {
private:
    std::string bookID;
    std::string title;
    std::string author;
    std::string genre;
    bool available;
    std::string borrowedByID;
    std::string borrowDate;
    std::string dueDate;
    
public:
    Book();
    Book(const std::string &id, const  std::string &t, const std::string &a, const  std::string &g);

    std::string getBookID() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getGenre() const;
    bool isAvailable() const;
    std::string getBorrowedByID() const;
    std::string getBorrowDate() const;
    std::string getDueDate() const;

    void setTitle(const std::string &t);
    void setAuthor(const std::string &a);
    void setGenre(const std::string &g);

    void borrowBook(const std::string &memberID, const std::string &bDate, const  std::string &dDate);
    void returnBook();
    double calculateFine() const;
    void displayBook() const;
};

#endif
