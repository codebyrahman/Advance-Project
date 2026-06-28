#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>

class BookNotFoundException : public std::exception {
public:
    const char* what() const noexcept override {
        return "Error: Book not found.";
    }
};

class MemberNotFoundException : public std::exception {
public:
    const char* what() const noexcept override {
        return "Error: Member not found.";
    }
};

class DuplicateBookException : public std::exception {
public:
    const char* what() const noexcept override {
        return "Error: A book with this ID already exists.";
    }
};

class DuplicateMemberException : public std::exception {
public:
    const char* what() const noexcept override {
        return "Error: A member with this ID already exists.";
    }
};

class BookAlreadyBorrowedException : public std::exception {
public:
    const char* what() const noexcept override {
        return "Error: This book is already borrowed.";
    }
};

class BookNotBorrowedException : public std::exception {
public:
    const char* what() const noexcept override {
        return "Error: This book is not currently borrowed.";
    }
};

class WrongBorrowerException : public std::exception {
public:
    const char* what() const noexcept override {
        return "Error: This book was not borrowed by this member.";
    }
};

class BorrowLimitException : public std::exception {
public:
    const char* what() const noexcept override {
        return "Error: Member cannot borrow more than 5 books.";
    }
};

class MemberHasBorrowedBooksException : public std::exception {
public:
    const char* what() const noexcept override {
        return "Error: Cannot remove member who still has borrowed books.";
    }
};

#endif