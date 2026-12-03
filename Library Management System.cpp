
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

// Book Structure
struct Book {
    int id;
    string title;
    string author;
    int totalCopies;
    int availableCopies;
};

// Member Structure
struct Member {
    int id;
    string name;
    string phone;
};

// Issue Record Structure
struct IssueRecord {
    int issueId;
    int bookId;
    int memberId;
    bool active;
};

// Library Management Class
class Library {
private:
    vector<Book> books;
    vector<Member> members;
    vector<IssueRecord> records;

    const string bookFile = "books.txt";
    const string memberFile = "members.txt";
    const string issueFile = "issue_records.txt";

    // Find book
    int findBook(int id) {
        for (int i = 0; i < (int)books.size(); i++) {
            if (books[i].id == id)
                return i;
        }
        return -1;
    }

    // Find member
    int findMember(int id) {
        for (int i = 0; i < (int)members.size(); i++) {
            if (members[i].id == id)
                return i;
        }
        return -1;
    }

    // Find issue record
    int findIssue(int id) {
        for (int i = 0; i < (int)records.size(); i++) {
            if (records[i].issueId == id &&
                records[i].active)
                return i;
        }
        return -1;
    }

    // Input integer safely
    int readInt(string message) {
        string input;

        while (true) {
            cout << message;
            getline(cin, input);

            try {
                size_t pos;
                int value = stoi(input, &pos);

                if (pos == input.size())
                    return value;
            }
            catch (...) {
            }

            cout << "Invalid input! Enter a number.\n";
        }
    }

    // Input text safely
    string readText(string message) {
        string value;

        while (true) {
            cout << message;
            getline(cin, value);

            if (!value.empty() &&
                value.find('|') == string::npos)
                return value;

            cout << "Input cannot be empty or contain |.\n";
        }
    }

    // Generate next book ID
    int nextBookId() {
        int id = 1001;
        for (const Book &b : books)
            if (b.id >= id)
                id = b.id + 1;
        return id;
    }

    // Generate next member ID
    int nextMemberId() {
        int id = 501;
        for (const Member &m : members)
            if (m.id >= id)
                id = m.id + 1;
        return id;
    }

    // Generate next issue ID
    int nextIssueId() {
        int id = 1;
        for (const IssueRecord &r : records)
            if (r.issueId >= id)
                id = r.issueId + 1;
        return id;
    }

    // Save books
    bool saveBooks() {
        ofstream file(bookFile);

        if (!file)
            return false;

        for (const Book &b : books) {
            file << b.id << "|"
                 << b.title << "|"
                 << b.author << "|"
                 << b.totalCopies << "|"
                 << b.availableCopies << "\n";
        }

        return file.good();
    }

    // Save members
    bool saveMembers() {
        ofstream file(memberFile);

        if (!file)
            return false;

        for (const Member &m : members) {
            file << m.id << "|"
                 << m.name << "|"
                 << m.phone << "\n";
        }

        return file.good();
    }

    // Save issue records
    bool saveRecords() {
        ofstream file(issueFile);

        if (!file)
            return false;

        for (const IssueRecord &r : records) {
            file << r.issueId << "|"
                 << r.bookId << "|"
                 << r.memberId << "|"
                 << r.active << "\n";
        }

        return file.good();
    }

    // Load books
    void loadBooks() {
        ifstream file(bookFile);
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            Book b;
            string id, total, available;

            if (getline(ss, id, '|') &&
                getline(ss, b.title, '|') &&
                getline(ss, b.author, '|') &&
                getline(ss, total, '|') &&
                getline(ss, available)) {
                try {
                    size_t p1, p2, p3;
                    b.id = stoi(id, &p1);
                    b.totalCopies = stoi(total, &p2);
                    b.availableCopies = stoi(available, &p3);

                    if (p1 == id.size() &&
                        p2 == total.size() &&
                        p3 == available.size() &&
                        b.id > 0 &&
                        b.totalCopies > 0 &&
                        b.availableCopies >= 0 &&
                        b.availableCopies <= b.totalCopies &&
                        findBook(b.id) == -1) {
                        books.push_back(b);
                    }
                }
                catch (...) {
                }
            }
        }
    }

    // Load members
    void loadMembers() {
        ifstream file(memberFile);
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            Member m;
            string id;

            if (getline(ss, id, '|') &&
                getline(ss, m.name, '|') &&
                getline(ss, m.phone)) {
                try {
                    size_t pos;
                    m.id = stoi(id, &pos);

                    if (pos == id.size() &&
                        m.id > 0 &&
                        findMember(m.id) == -1) {
                        members.push_back(m);
                    }
                }
                catch (...) {
                }
            }
        }
    }

    // Load issue records
    void loadRecords() {
        ifstream file(issueFile);
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            IssueRecord r;
            string issue, book, member, active;

            if (getline(ss, issue, '|') &&
                getline(ss, book, '|') &&
                getline(ss, member, '|') &&
                getline(ss, active)) {
                try {
                    size_t p1, p2, p3;
                    r.issueId = stoi(issue, &p1);
                    r.bookId = stoi(book, &p2);
                    r.memberId = stoi(member, &p3);

                    if (p1 != issue.size() ||
                        p2 != book.size() ||
                        p3 != member.size())
                        continue;

                    if (r.issueId <= 0 ||
                        r.bookId <= 0 ||
                        r.memberId <= 0 ||
                        (active != "0" && active != "1"))
                        continue;

                    r.active = (active == "1");

                    if (findBook(r.bookId) != -1 &&
                        findMember(r.memberId)) {
                        records.push_back(r);
                    }
                }
                catch (...) {
                }
            }
        }
    }

public:
    // Constructor
    Library() {
        loadBooks();
        loadMembers();
        loadRecords();
    }

    // Add book
    void addBook() {
        cout << "\n===== ADD NEW BOOK =====\n";

        Book b;

        b.id = nextBookId();
        b.title = readText("Enter Book Title: ");
        b.author = readText("Enter Author Name: ");

        b.totalCopies = readInt("Enter Number of Copies: ");

        if (b.totalCopies <= 0) {
            cout << "Number of copies must be positive!\n";
            return;
        }

        b.availableCopies = b.totalCopies;

        books.push_back(b);

        if (!saveBooks()) {
            books.pop_back();
            cout << "Error saving book!\n";
            return;
        }

        cout << "\nBook added successfully!\n";
        cout << "Book ID: " << b.id << "\n";
    }

    // Display all books
    void displayBooks() {
        cout << "\n========== BOOK LIST ==========\n";

        if (books.empty()) {
            cout << "No books available!\n";
            return;
        }

        cout << left
             << setw(8) << "ID"
             << setw(25) << "Title"
             << setw(22) << "Author"
             << setw(10) << "Total"
             << "Available\n";

        cout << "-------------------------------------------------------------------\n";

        for (const Book &b : books) {
            cout << left
                 << setw(8) << b.id
                 << setw(25) << b.title.substr(0, 24)
                 << setw(22) << b.author.substr(0, 21)
                 << setw(10) << b.totalCopies
                 << b.availableCopies << "\n";
        }
    }

    // Search by title
    void searchByTitle() {
        cout << "\n===== SEARCH BY TITLE =====\n";

        string title = readText("Enter Book Title: ");
        bool found = false;

        for (const Book &b : books) {
            if (b.title.find(title) != string::npos) {
                cout << "\nBook ID: " << b.id
                     << "\nTitle: " << b.title
                     << "\nAuthor: " << b.author
                     << "\nAvailable Copies: "
                     << b.availableCopies << "\n";
                found = true;
            }
        }

        if (!found)
            cout << "No matching book found!\n";
    }

    // Search by author
    void searchByAuthor() {
        cout << "\n===== SEARCH BY AUTHOR =====\n";

        string author = readText("Enter Author Name: ");
        bool found = false;

        for (const Book &b : books) {
            if (b.author.find(author) != string::npos) {
                cout << "\nBook ID: " << b.id
                     << "\nTitle: " << b.title
                     << "\nAuthor: " << b.author
                     << "\nAvailable Copies: "
                     << b.availableCopies << "\n";
                found = true;
            }
        }

        if (!found)
            cout << "No matching author found!\n";
    }

    // Register member
    void addMember() {
        cout << "\n===== REGISTER MEMBER =====\n";

        Member m;

        m.id = nextMemberId();
        m.name = readText("Enter Member Name: ");
        m.phone = readText("Enter Phone Number: ");

        members.push_back(m);

        if (!saveMembers()) {
            members.pop_back();
            cout << "Error saving member!\n";
            return;
        }

        cout << "\nMember registered successfully!\n";
        cout << "Member ID: " << m.id << "\n";
    }

    // Display members
    void displayMembers() {
        cout << "\n========== MEMBER LIST ==========\n";

        if (members.empty()) {
            cout << "No members registered!\n";
            return;
        }

        for (const Member &m : members) {
            cout << "\nMember ID: " << m.id;
            cout << "\nName: " << m.name;
            cout << "\nPhone: " << m.phone << "\n";
            cout << "-----------------------------\n";
        }
    }

    // Issue book
    void issueBook() {
        cout << "\n===== ISSUE BOOK =====\n";

        int bookId = readInt("Enter Book ID: ");
        int memberId = readInt("Enter Member ID: ");

        int bi = findBook(bookId);
        int mi = findMember(memberId);

        if (bi == -1) {
            cout << "Book not found!\n";
            return;
        }

        if (mi == -1) {
            cout << "Member not found!\n";
            return;
        }

        if (books[bi].availableCopies <= 0) {
            cout << "Book is currently unavailable!\n";
            return;
        }

        int issueId = nextIssueId();

        books[bi].availableCopies--;

        IssueRecord r;
        r.issueId = issueId;
        r.bookId = bookId;
        r.memberId = memberId;
        r.active = true;

        records.push_back(r);

        if (!saveBooks() || !saveRecords()) {
            books[bi].availableCopies++;
            records.pop_back();
            saveBooks();
            saveRecords();
            cout << "Unable to save issue transaction!\n";
            return;
        }

        cout << "\nBook issued successfully!\n";
        cout << "Issue ID: " << issueId << "\n";
        cout << "Member: " << members[mi].name << "\n";
        cout << "Book: " << books[bi].title << "\n";
    }

    // Return book
    void returnBook() {
        cout << "\n===== RETURN BOOK =====\n";

        int issueId = readInt("Enter Issue ID: ");
        int ri = findIssue(issueId);

        if (ri == -1) {
            cout << "Active issue record not found!\n";
            return;
        }

        int bi = findBook(records[ri].bookId);

        if (bi == -1) {
            cout << "Book record not found!\n";
            return;
        }

        books[bi].availableCopies++;
        records[ri].active = false;

        if (!saveBooks() || !saveRecords()) {
            books[bi].availableCopies--;
            records[ri].active = true;
            saveBooks();
            saveRecords();
            cout << "Unable to save return transaction!\n";
            return;
        }

        cout << "\nBook returned successfully!\n";
        cout << "Book Title: " << books[bi].title << "\n";
    }

    // Display issue records
    void displayIssuedBooks() {
        cout << "\n===== ISSUE RECORDS =====\n";

        bool found = false;

        for (const IssueRecord &r : records) {
            if (r.active) {
                int bi = findBook(r.bookId);
                int mi = findMember(r.memberId);

                if (bi != -1 && mi != -1) {
                    cout << "\nIssue ID: " << r.issueId;
                    cout << "\nBook: " << books[bi].title;
                    cout << "\nMember: " << members[mi].name;
                    cout << "\nBook ID: " << r.bookId;
                    cout << "\nMember ID: " << r.memberId << "\n";
                    found = true;
                }
            }
        }

        if (!found)
            cout << "No active issue records found!\n";
    }

    // Main menu
    void menu() {
        int choice;

        do {
            cout << "\n";
            cout << "=====================================\n";
            cout << "       LIBRARY MANAGEMENT SYSTEM\n";
            cout << "=====================================\n";

            cout << "1. Add New Book\n";
            cout << "2. Display All Books\n";
            cout << "3. Search Book by Title\n";
            cout << "4. Search Book by Author\n";
            cout << "5. Register Member\n";
            cout << "6. Display All Members\n";
            cout << "7. Issue Book\n";
            cout << "8. Return Book\n";
            cout << "9. Display Issued Books\n";
            cout << "10. Exit\n";

            cout << "=====================================\n";

            choice = readInt("Enter Your Choice: ");

            switch (choice) {
                case 1:
                    addBook();
                    break;

                case 2:
                    displayBooks();
                    break;

                case 3:
                    searchByTitle();
                    break;

                case 4:
                    searchByAuthor();
                    break;

                case 5:
                    addMember();
                    break;

                case 6:
                    displayMembers();
                    break;

                case 7:
                    issueBook();
                    break;

                case 8:
                    returnBook();
                    break;

                case 9:
                    displayIssuedBooks();
                    break;

                case 10:
                    cout << "\nThank you for using Library Management System!\n";
                    break;

                default:
                    cout << "\nInvalid Choice! Try Again.\n";
            }

        } while (choice != 10);
    }
};

// Main Function
int main() {
    Library library;

    cout << "Welcome to Library Management System!\n";

    library.menu();

    return 0;
}
