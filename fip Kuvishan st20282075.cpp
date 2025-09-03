#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

// Structure to represent book details
struct Book {
    int id;
    string title;
    string author;
    double price;
    int quantity;
};

// Structure to represent user details
struct User {
    string username;
    string password;
    bool isAdmin;
};

// Function prototypes
bool authenticateUser(const vector<User>& users, string username, string password);
void displayMenu(bool isAdmin);
void viewBooks(const vector<Book>& books);
void addBook(vector<Book>& books);
void updateBook(vector<Book>& books);
void deleteBook(vector<Book>& books);
void manageSales(vector<Book>& books);
void viewCompanyDetails();

int main() {
    vector<User> users = { {"admin", "admin123", true}, {"user", "user123", false} };

    vector<Book> books = {
        {1, "The Catcher in the Rye", "J.D. Salinger", 15.99, 50},
        {2, "To Kill a Mockingbird", "Harper Lee", 12.50, 30},
        {3, "1984", "George Orwell", 9.99, 25},
        {4, "The Great Gatsby", "F. Scott Fitzgerald", 13.75, 40},
        {5, "One Hundred Years of Solitude", "Gabriel Garcia Marquez", 14.95, 20},
        {6, "Brave New World", "Aldous Huxley", 11.25, 35},
        {7, "Moby-Dick", "Herman Melville", 16.50, 45},
        {8, "The Lord of the Rings", "J.R.R. Tolkien", 19.99, 15},
        {9, "Pride and Prejudice", "Jane Austen", 10.99, 50},
        {10, "The Hobbit", "J.R.R. Tolkien", 14.50, 25},
        {11, "Frankenstein", "Mary Shelley", 12.75, 30},
        // Add more books as needed
    };

    string username, password;
    cout << "===== LOGIN =====\n";
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    if (!authenticateUser(users, username, password)) {
        cout << "Login failed. Exiting the application.\n";
        return 1;
    }

    int choice;

    do {
        displayMenu(users[0].isAdmin); // Pass the isAdmin status for menu display
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            viewBooks(books);
            break;
        case 2:
            addBook(books);
            break;
        case 3:
            updateBook(books);
            break;
        case 4:
            deleteBook(books);
            break;
        case 5:
            manageSales(books);
            break;
        case 6:
            viewCompanyDetails();
            break;
        case 7:
            cout << "Logging out. Have a great day!\n";
            break;
        case 8:
            cout << "Exiting the application. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 7 && choice != 8);

    return 0;
}

bool authenticateUser(const vector<User>& users, string username, string password) {
    for (const User& user : users) {
        if (user.username == username && user.password == password) {
            cout << "Login successful. Welcome, " << username << "!\n";
            return true;
        }
    }
    return false;
}

void displayMenu(bool isAdmin) {
    cout << "\n===== GENIUS BOOKS MANAGEMENT SYSTEM =====\n";
    cout << "1. View available book details\n";
    cout << "2. Add book details\n";
    cout << "3. Update book details\n";
    cout << "4. Delete book details\n";
    cout << "5. Manage sales details\n";
    cout << "6. View company details\n";
    cout << "7. Logout\n";
    cout << "8. Exit\n";

    if (!isAdmin) {
        // Remove admin-only options
        cout << "Note: Options 3 and 6 are only available to administrators.\n";
    }
}

void viewBooks(const vector<Book>& books) {
    cout << "\n===== AVAILABLE BOOKS =====\n";
    cout << "ID\tTitle\t\t\t\tAuthor\t\t\tPrice\tQuantity\n";

    for (const Book& book : books) {
        cout << left << setw(8) << book.id
            << setw(30) << book.title
            << setw(25) << book.author
            << setw(12) << fixed << setprecision(2) << book.price
            << setw(12) << book.quantity << "\n";
    }
    cout << "\n";
}

void addBook(vector<Book>& books) {
    Book newBook;
    cout << "Enter Book ID: ";
    cin >> newBook.id;
    cout << "Enter Title: ";
    cin.ignore();
    getline(cin, newBook.title);
    cout << "Enter Author: ";
    getline(cin, newBook.author);
    cout << "Enter Price: ";
    cin >> newBook.price;
    cout << "Enter Quantity: ";
    cin >> newBook.quantity;

    books.push_back(newBook);

    cout << "Book added successfully!\n";
}

void updateBook(vector<Book>& books) {
    int bookId;
    cout << "Enter the ID of the book you want to update: ";
    cin >> bookId;

    auto it = find_if(books.begin(), books.end(), [bookId](const Book& book) {

        return book.id == bookId;
        });

    if (it != books.end()) {
        cout << "Enter new details for the book:\n";
        cout << "Enter Title: ";
        cin.ignore();
        getline(cin, it->title);

        cout << "Enter Author: ";
        getline(cin, it->author);

        cout << "Enter Price: ";
        cin >> it->price;

        cout << "Enter Quantity: ";
        cin >> it->quantity;

        cout << "Book updated successfully!\n";
    }
    else {
        cout << "Book not found.\n";
    }
}

void deleteBook(vector<Book>& books) {
    int bookId;
    cout << "Enter the ID of the book you want to delete: ";
    cin >> bookId;

    auto it = find_if(books.begin(), books.end(), [bookId](const Book& book) {
        return book.id == bookId;
        });

    if (it != books.end()) {
        books.erase(it);
        cout << "Book deleted successfully!\n";
    }
    else {
        cout << "Book not found.\n";
    }
}

void manageSales(vector<Book>& books) {
    int bookId, quantitySold;
    cout << "Enter the ID of the book you sold: ";
    cin >> bookId;

    auto it = find_if(books.begin(), books.end(), [bookId](const Book& book) {
        return book.id == bookId;
        });

    if (it != books.end()) {
        cout << "Enter the quantity sold: ";
        cin >> quantitySold;

        if (quantitySold <= it->quantity) {
            it->quantity -= quantitySold;
            cout << "Sale recorded successfully!\n";
        }
        else {
            cout << "Error: Not enough quantity in stock.\n";
        }
    }
    else {
        cout << "Book not found.\n";
    }
}

void viewCompanyDetails() {
    cout << "\n===== GENIUS BOOKS COMPANY DETAILS =====\n";
    cout << "----------------------------------------------------------------\n";
    cout << "Company Details\n";
    cout << "-----------------------------------------------------------------\n";
    cout << "Company Name : Genius Books Company\n";
    cout << "Location : 12 / A Featherstone Street, UK\n";
    cout << "Contact Number : +441234567890\n";
    cout << "E - MAIL : sales@geniusbooks.co.uk\n";
    cout << "----------------------------------------------------------------\n";
    // Implement code to display company details
}

