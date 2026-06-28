#include "../include/Library.h"
#include "../include/Exceptions.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include<cctype>

std::string Library::getToday() const{
    time_t now = time(0);
    tm* t = localtime(&now);

    std::string day   = std::to_string(t->tm_mday);
    std::string month = std::to_string(t->tm_mon + 1);
    std::string year  = std::to_string(t->tm_year + 1900);

    if (day.length() == 1)   day   = "0" + day;
    if (month.length() == 1) month = "0" + month;

    return day + "/" + month + "/" + year;
}

std::string Library::getDueDate() {
    time_t now = time(0);
    now = now + (14 * 24 * 60 * 60);
    tm* t = localtime(&now);

    std::string day   = std::to_string(t->tm_mday);
    std::string month = std::to_string(t->tm_mon + 1);
    std::string year  = std::to_string(t->tm_year + 1900);

    if (day.length() == 1)   day   = "0" + day;
    if (month.length() == 1) month = "0" + month;

    return day + "/" + month + "/" + year;
}

int Library::findBook(const std::string&bookID) const {
    for (int i = 0; i < books.size(); i++) {
        if (books[i].getBookID() == bookID) {
            return i;
        }
    }
    return -1;
}

int Library::findMember(const std::string&memberID) const    {
    for (int i = 0; i < members.size(); i++) {
        if (members[i].getMemberID() == memberID) {
            return i;
        }
    }
    return -1;
}

void Library::saveTransaction(const std::string&msg) {
    std::ofstream file("build/transactions.txt", std::ios::app);
    if (file.is_open()) {
        file << "[" << getToday() << "] " << msg << std::endl;
        file.close();
    }
}

Library::Library() {
    libraryName = "City Library";
}

Library::Library(const std::string&name) {
    libraryName = name;
}

Library::~Library() {
    saveAll();
}

void Library::addBook(const Book &b) {
    if (findBook(b.getBookID()) != -1) {
        throw DuplicateBookException();
    }
    books.push_back(b);
    saveTransaction("Added book: " + b.getBookID() + " - " + b.getTitle());
    std::cout << "  Book added successfully." << std::endl;
}

void Library::removeBook(const std::string&bookID) {
    int index = findBook(bookID);

    if (index == -1) {
        throw BookNotFoundException();
    }

    if (books[index].isAvailable() == false) {
        throw BookAlreadyBorrowedException();
    }

    std::string title = books[index].getTitle();
    books.erase(books.begin() + index);
    saveTransaction("Removed book: " + bookID + " - " + title);
    std::cout << "  Book removed." << std::endl;
}

void Library::updateBook(std::string&bookID) {
    int index = findBook(bookID);

    if (index == -1) {
        throw BookNotFoundException();
    }

    std::cout << "  Current details:" << std::endl;
    books[index].displayBook();
    std::cout << std::endl;

    std::string input;
    std::cin.ignore();

    std::cout << "  New title (press Enter to keep current): ";
    std::getline(std::cin, input);
    if (input != "") {
        books[index].setTitle(input);
    }

    std::cout << "  New author (press Enter to keep current): ";
    std::getline(std::cin, input);
    if (input != "") {
        books[index].setAuthor(input);
    }

    std::cout << "  New genre (press Enter to keep current): ";
    std::getline(std::cin, input);
    if (input != "") {
        books[index].setGenre(input);
    }

    saveTransaction("Updated book: " + bookID);
    std::cout << "  Book updated successfully." << std::endl;
}

void Library::showAllBooks() const {
    if (books.size() == 0) {
        std::cout << "  No books in the library." << std::endl;
        return;
    }

    std::cout << "  Total: " << books.size() << " books" << std::endl;

    for (int i = 0; i < books.size(); i++) {
        std::cout << "  Book " << (i + 1) << ":" << std::endl;
        books[i].displayBook();
    }
}

void Library::showAvailableBooks() const {
    int count = 0;

    for (int i = 0; i < books.size(); i++) {
        if (books[i].isAvailable() == true) {
            count++;
            std::cout << "  Book " << count << ":" << std::endl;
            books[i].displayBook();
        }
    }

    if (count == 0) {
        std::cout << "  No available books right now." << std::endl;
    } else {
        std::cout << "  Available: " << count << " books" << std::endl;
    }
}

void Library::addMember(const Member &m) {
    if (findMember(m.getMemberID()) != -1) {
    throw DuplicateMemberException();

    }
    members.push_back(m);
    saveTransaction("Registered member: " + m.getMemberID() + " - " + m.getMemberName());
    std::cout << "  Member registered successfully." << std::endl;
}

void Library::removeMember(std::string memberID) {
    int index = findMember(memberID);

    if (index == -1) {
    throw MemberNotFoundException();
    }

    if (members[index].getBorrowedCount() > 0) {
    throw MemberHasBorrowedBooksException(); 
    }

    std::string name = members[index].getMemberName();
    members.erase(members.begin() + index);
    saveTransaction("Removed member: " + memberID + " - " + name);
    std::cout << "  Member removed." << std::endl;
}

void Library::showAllMembers() const{
    if (members.size() == 0) {
        std::cout << "  No members registered." << std::endl;
        return;
    }

    std::cout << "  Total: " << members.size() << " members" << std::endl;

    for (int i = 0; i < members.size(); i++) {
        std::cout << "  Member " << (i + 1) << ":" << std::endl;
        members[i].displayMember();
    }
}

void Library::showMemberBooks(const std::string&memberID) const{
    int mIndex = findMember(memberID);

    if (mIndex == -1) {
    throw MemberNotFoundException();
    }

    std::cout << "  Member: " << members[mIndex].getMemberName() << std::endl;
    std::cout << "  Currently Borrowed Books:" << std::endl;

    std::vector<std::string> bookList = members[mIndex].getBorrowedBooks();

    if (bookList.size() == 0) {
        std::cout << "  No books borrowed." << std::endl;
        return;
    }

    for (int i = 0; i < bookList.size(); i++) {
        int bIndex = findBook(bookList[i]);
        if (bIndex != -1) {
            books[bIndex].displayBook();
        }
    }
}

void Library::borrowBook(const std::string &memberID, const std::string &bookID) {
    int mIndex = findMember(memberID);
    if (mIndex == -1) {
    throw MemberNotFoundException();
    }

    int bIndex = findBook(bookID);
    if (bIndex == -1) {
    throw BookNotFoundException();
    }

    if (books[bIndex].isAvailable() == false) {
    throw BookAlreadyBorrowedException();
    }

    if (members[mIndex].hasBorrowed(bookID) == true) {
    throw BookAlreadyBorrowedException();
    }

    if (members[mIndex].getBorrowedCount() >= 5) {
    throw BorrowLimitException();
    }

    std::string today = getToday();
    std::string due   = getDueDate();

    books[bIndex].borrowBook(memberID, today, due);
    members[mIndex].addBorrowedBook(bookID);

    saveTransaction("Borrowed: Member " + memberID + " borrowed Book " + bookID + " due " + due);

    std::cout << "  Book borrowed successfully!" << std::endl;
    std::cout << "  Due Date: " << due << std::endl;
}

void Library::returnBook(const std::string &memberID, const std::string &bookID) {
    int mIndex = findMember(memberID);
    if (mIndex == -1) {
    throw MemberNotFoundException();
    }

    int bIndex = findBook(bookID);
    if (bIndex == -1) {
    throw BookNotFoundException();
    }

    if (books[bIndex].isAvailable() == true) {
    throw BookNotBorrowedException();
    }

    if (books[bIndex].getBorrowedByID() != memberID) {
    throw WrongBorrowerException();
    }

    double fine = books[bIndex].calculateFine();
    if (fine > 0) {
        std::cout << "  ** OVERDUE FINE: " << fine << " TRY **" << std::endl;
    }

    books[bIndex].returnBook();
    members[mIndex].removeBorrowedBook(bookID);

    saveTransaction("Returned: Member " + memberID + " returned Book " + bookID);
    std::cout << "  Book returned successfully." << std::endl;
}

void Library::searchByBookID(const std::string &bookID) const {
    int index = findBook(bookID);

    if (index == -1) {
        std::cout << "  No book found with ID: " << bookID << std::endl;
        return;
    }

    books[index].displayBook();
}

void Library::searchByTitle(const std::string &keyword) const {
    int found = 0;

    if(keyword.empty())
    {
        std::cout<<"Search Keyword cannot be empty"<<std::endl;
        return;
    }

    std::cout << "  Searching for: " << keyword << std::endl;

    for (int i = 0; i < books.size(); i++) {
        std::string lowerTitle   = books[i].getTitle();
        std::string lowerKeyword = keyword;

        for (int j = 0; j < lowerTitle.size(); j++) {
            lowerTitle[j] = std::tolower(lowerTitle[j]);
        }
        for (int j = 0; j < lowerKeyword.size(); j++) {
            lowerKeyword[j] = std::tolower(lowerKeyword[j]);
        }

        if (lowerTitle.find(lowerKeyword) != std::string::npos) {
            found++;
            std::cout << "  Result " << found << ":" << std::endl;
            books[i].displayBook();
        }
    }

    if (found == 0) {
        std::cout << "  No books found with that title." << std::endl;
    }
}

void Library::searchByMemberID(const std::string &memberID) const {
    int index = findMember(memberID);

    if (index == -1) {
        std::cout << "  No member found with ID: " << memberID << std::endl;
        return;
    }

    members[index].displayMember();
}

void Library::showOverdueBooks() const{
    int count = 0;

    std::cout << "  --- Overdue Books ---" << std::endl;

    for (int i = 0; i < books.size(); i++) {
        if (books[i].isAvailable() == false) {
            double fine = books[i].calculateFine();
            if (fine > 0) {
                count++;
                std::cout << "  Book ID  : " << books[i].getBookID() << std::endl;
                std::cout << "  Title    : " << books[i].getTitle() << std::endl;
                std::cout << "  Due Date : " << books[i].getDueDate() << std::endl;
                std::cout << "  Borrower : " << books[i].getBorrowedByID() << std::endl;
                std::cout << "  Fine     : $" << fine << std::endl;
            }
        }
    }

    if (count == 0) {                   
        std::cout << "  No overdue books." << std::endl;
    } else {
        std::cout << "  Total overdue: " << count << std::endl;
    }
}

void Library::showTransactions() const{
    std::ifstream file("build/transactions.txt");

    if (!file.is_open()) {
        std::cout << "  No transaction history yet." << std::endl;
        return;
    }

    std::string line;
    int count = 0;

    std::cout << "  --- Transaction History ---" << std::endl;
    while (getline(file, line)) {
        std::cout << "  " << line << std::endl;
        count++;
    }

    file.close();

    if (count == 0) {
        std::cout << "  No transactions recorded." << std::endl;
    }
}

void Library::saveBooks() const{
    std::ofstream file("build/books.txt");

    if (!file.is_open()) {
        std::cout << "  Error: Could not save books to file." << std::endl;
        return;
    }

    for (int i = 0; i < books.size(); i++) {
        file << books[i].getBookID()       << "|";
        file << books[i].getTitle()        << "|";
        file << books[i].getAuthor()       << "|";
        file << books[i].getGenre()        << "|";
        file << books[i].isAvailable()     << "|";
        file << books[i].getBorrowedByID() << "|";
        file << books[i].getBorrowDate()   << "|";
        file << books[i].getDueDate()      << std::endl;
    }

    file.close();
}

void Library::loadBooks() {
    std::ifstream file("build/books.txt");

    if (!file.is_open()) {
        std::cout << "No books file found.\n";
        return;
    }

    std::string line;
    while (getline(file, line)) {
        if (line == "") continue;

        std::string parts[8];
        int partIndex = 0;
        std::string current = "";

        for (int i = 0; i < line.size(); i++) {
            if (line[i] == '|') {
                 if (partIndex >= 8) {
                    break;
                }
                parts[partIndex] = current;
                partIndex++;
                current = "";
            } else {
                current += line[i];
            }
        }
        parts[partIndex] = current;

        Book b(parts[0], parts[1], parts[2], parts[3]);

        if (parts[4] == "0") {
            b.borrowBook(parts[5], parts[6], parts[7]);
        }

        books.push_back(b);
    }

    file.close();
}

void Library::saveMembers() const{
    std::ofstream file("build/members.txt");

    if (!file.is_open()) {
        std::cout << "  Error: Could not save members to file." << std::endl;
        return;
    }

    for (int i = 0; i < members.size(); i++) {
        file << members[i].getMemberID()   << "|";
        file << members[i].getMemberName() << "|";
        file << members[i].getEmail()      << "|";
        file << members[i].getPhone()      << "|";

        std::vector<std::string> borrowed = members[i].getBorrowedBooks();
        for (int j = 0; j < borrowed.size(); j++) {
            if (j > 0) file << ",";
            file << borrowed[j];
        }
        file << std::endl;
    }

    file.close();
}

void Library::loadMembers() {
    std::ifstream file("build/members.txt");

    if (!file.is_open()) {
        return;
    }

    std::string line;
    while (getline(file, line)) {
        if (line == "") continue;

        std::string parts[5];
        int partIndex = 0;
        std::string current = "";

        for (int i = 0; i < line.size(); i++) {
            if (line[i] == '|') {
                parts[partIndex] = current;
                partIndex++;
                current = "";
            } else {
                current += line[i];
            }
        }
        parts[partIndex] = current;

        Member m(parts[0], parts[1], parts[2], parts[3]);

        if (parts[4] != "") {
            std::string bookIDs = parts[4];
            std::string bookID  = "";
            for (int i = 0; i < bookIDs.size(); i++) {
                if (bookIDs[i] == ',') {
                    if (bookID != "") {
                        m.addBorrowedBook(bookID);
                        bookID = "";
                    }
                } else {
                    bookID += bookIDs[i];
                }
            }
            if (bookID != "") {
                m.addBorrowedBook(bookID);
            }
        }

        members.push_back(m);
    }

    file.close();
}

void Library::saveAll() const{
    saveBooks();
    saveMembers();
}

void Library::loadAll() {
    loadBooks();
    loadMembers();
}
