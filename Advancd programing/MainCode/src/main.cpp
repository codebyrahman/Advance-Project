#include <iostream>
#include <string>
#include <exception>
#include <limits>
#include "../include/Library.h"

using namespace std;

void showMainMenu() {
    cout << endl;
    cout << "       Welcome to the Library        " << endl;
    cout << "       Library Management System       " << endl;
    cout << endl;
    cout << "  1. Book Management" << endl;
    cout << "  2. Member Management" << endl;
    cout << "  3. Borrow a Book" << endl;
    cout << "  4. Return a Book" << endl;
    cout << "  5. Search" << endl;
    cout << "  6. Reports" << endl;
    cout << "  7. Save Data" << endl;
    cout << "  8. Exit" << endl;
    cout << "  Choice: ";
}

void bookMenu(Library &lib) {
    int choice = 0;

    while (choice != 6) {
        cout << endl;
        cout << "    Book Management " << endl;
        cout << "  1. Add New Book" << endl;
        cout << "  2. Remove Book" << endl;
        cout << "  3. Update Book" << endl;
        cout << "  4. View All Books" << endl;
        cout << "  5. View Available Books" << endl;
        cout << "  6. Back" << endl;
        cout << "  Choice: ";
        cin >> choice;

        if (choice == 1) {
            string id, title, author, genre;

            cout << "  Enter Book ID   : ";
            cin >> id;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "  Enter Title     : ";
            getline(cin, title);

            cout << "  Enter Author    : ";
            getline(cin, author);

            cout << "  Enter Genre     : ";
            getline(cin, genre);

            try {
                Book b(id, title, author, genre);
                lib.addBook(b);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 2) {
            string id;

            cout << "  Enter Book ID to remove: ";
            cin >> id;

            try {
                lib.removeBook(id);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 3) {
            string id;

            cout << "  Enter Book ID to update: ";
            cin >> id;

            try {
                lib.updateBook(id);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 4) {
            try {
                lib.showAllBooks();
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 5) {
            try {
                lib.showAvailableBooks();
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 6) {
            break;

        } else {
            cout << "  Invalid choice." << endl;
        }
    }
}

void memberMenu(Library &lib) {
    int choice = 0;

    while (choice != 5) {
        cout << endl;
        cout << "   Member Management " << endl;
        cout << "  1. Register New Member" << endl;
        cout << "  2. Remove Member" << endl;
        cout << "  3. View All Members" << endl;
        cout << "  4. View Member's Borrowed Books" << endl;
        cout << "  5. Back" << endl;
        cout << "  Choice: ";
        cin >> choice;

        if (choice == 1) {
            string id, name, email, phone;

            cout << "  Enter Member ID : ";
            cin >> id;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "  Enter Name      : ";
            getline(cin, name);

            cout << "  Enter Email     : ";
            getline(cin, email);

            cout << "  Enter Phone     : ";
            getline(cin, phone);

            try {
                Member m(id, name, email, phone);
                lib.addMember(m);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 2) {
            string id;

            cout << "  Enter Member ID to remove: ";
            cin >> id;

            try {
                lib.removeMember(id);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 3) {
            try {
                lib.showAllMembers();
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 4) {
            string id;

            cout << "  Enter Member ID: ";
            cin >> id;

            try {
                lib.showMemberBooks(id);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 5) {
            break;

        } else {
            cout << "  Invalid choice." << endl;
        }
    }
}

void searchMenu(Library &lib) {
    int choice = 0;

    while (choice != 4) {
        cout << endl;
        cout << "  Search " << endl;
        cout << "  1. Search Book by ID" << endl;
        cout << "  2. Search Book by Title" << endl;
        cout << "  3. Search Member by ID" << endl;
        cout << "  4. Back" << endl;
        cout << "  Choice: ";
        cin >> choice;

        if (choice == 1) {
            string id;

            cout << "  Enter Book ID: ";
            cin >> id;

            try {
                lib.searchByBookID(id);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 2) {
            string keyword;

            cout << "  Enter title keyword: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, keyword);

            try {
                lib.searchByTitle(keyword);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 3) {
            string id;

            cout << "  Enter Member ID: ";
            cin >> id;

            try {
                lib.searchByMemberID(id);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 4) {
            break;

        } else {
            cout << "  Invalid choice." << endl;
        }
    }
}

void reportsMenu(Library &lib) {
    int choice = 0;

    while (choice != 3) {
        cout << endl;
        cout << "   Reports " << endl;
        cout << "  1. View Overdue Books" << endl;
        cout << "  2. View Transaction History" << endl;
        cout << "  3. Back" << endl;
        cout << "  Choice: ";
        cin >> choice;

        if (choice == 1) {
            try {
                lib.showOverdueBooks();
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 2) {
            try {
                lib.showTransactions();
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 3) {
            break;

        } else {
            cout << "  Invalid choice." << endl;
        }
    }
}

int main() {
    Library lib("City Public Library");

    try {
        lib.loadAll();
    } catch (const exception &e) {
        cout << "  Error while loading data: " << e.what() << endl;
    }

    int choice = 0;

    while (choice != 8) {
        showMainMenu();
        cin >> choice;

        if (choice == 1) {
            bookMenu(lib);

        } else if (choice == 2) {
            memberMenu(lib);

        } else if (choice == 3) {
            string memberID, bookID;

            cout << "  Enter Member ID : ";
            cin >> memberID;

            cout << "  Enter Book ID   : ";
            cin >> bookID;

            try {
                lib.borrowBook(memberID, bookID);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 4) {
            string memberID, bookID;

            cout << "  Enter Member ID : ";
            cin >> memberID;

            cout << "  Enter Book ID   : ";
            cin >> bookID;

            try {
                lib.returnBook(memberID, bookID);
            } catch (const exception &e) {
                cout << "  " << e.what() << endl;
            }

        } else if (choice == 5) {
            searchMenu(lib);

        } else if (choice == 6) {
            reportsMenu(lib);

        } else if (choice == 7) {
            try {
                lib.saveAll();
                cout << "  Data saved." << endl;
            } catch (const exception &e) {
                cout << "  Error while saving data: " << e.what() << endl;
            }

        } else if (choice == 8) {
            try {
                lib.saveAll();
            } catch (const exception &e) {
                cout << "  Error while saving data: " << e.what() << endl;
            }

            cout << "\n Ma3a Al salama " << endl;

        } else {
            cout << "  Invalid choice. Enter a number from 1 to 8." << endl;
        }
    }

    return 0;
}
