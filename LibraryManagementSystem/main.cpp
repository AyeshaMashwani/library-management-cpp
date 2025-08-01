#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip> // For formatting output

struct Book {
    int id;
    std::string title;
    std::string author;
    double price;
    Book* next;
};

// Function to create a new book node
Book* createBookNode(int id, const std::string& title, const std::string& author, double price) {
    Book* newBook = new Book;
    newBook->id = id;
    newBook->title = title;
    newBook->author = author;
    newBook->price = price;
    newBook->next = 0;
    return newBook;
}

// Function to add a book to the end of a linked list
void addBook(Book*& head, Book* newBook) {
    if (!head) {
        head = newBook;
    } else {
        Book* current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = newBook;
    }
}

// Function to display the book inventory
void displayInventory(Book* head) {
    std::cout << "\nBook Inventory:\n";
    std::cout << std::left << std::setw(5) << "ID" << std::setw(30) << "Title" << std::setw(25) << "Author" << std::setw(10) << "Price" << std::endl;
    std::cout << "------------------------------------------------------------------\n";
    Book* current = head;
    while (current) {
        std::cout << std::left << std::setw(5) << current->id << std::setw(30) << current->title << std::setw(25) << current->author << std::setw(10) << std::fixed << std::setprecision(2) << current->price << std::endl;
        current = current->next;
    }
    std::cout << std::endl;
}

// Function to remove a book from a linked list by ID
void removeBook(Book*& head, int id) {
    if (!head) {
        return;
    }
    if (head->id == id) {
        Book* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    Book* current = head;
    while (current->next) {
        if (current->next->id == id) {
            Book* temp = current->next;
            current->next = current->next->next;
            delete temp;
            return;
        }
        current = current->next;
    }
}

// Function to find a book by ID
Book* findBook(Book* head, int id) {
    Book* current = head;
    while (current) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return 0;
}

// Function to load books from a file
Book* loadBooksFromFile(const std::string& filename) {
    std::ifstream file("books.txt");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return 0;
    }

    Book* head = 0;
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        int id;
        std::string title, author;
        double price;

        if (ss >> id) {
            ss.ignore(2); // Ignore the space and the first quote
            std::getline(ss, title, '"');
            ss.ignore(2); // Ignore the space and the next quote
            std::getline(ss, author, '"');
            if (ss >> price) {
                Book* newBook = createBookNode(id, title, author, price);
                addBook(head, newBook);
            } else {
                std::cerr << "Warning: Invalid line format: " << line << std::endl;
            }
        } else {
            std::cerr << "Warning: Invalid line format: " << line << std::endl;
        }
    }
    file.close();
    return head;
}

// Function to display the user's collection and generate a summary report
void displayCollectionAndReport(Book* head) {
    std::cout << "\nYour Collection:\n";
    std::cout << std::left << std::setw(5) << "ID" << std::setw(30) << "Title" << std::setw(25) << "Author" << std::setw(10) << "Price" << std::endl;
    std::cout << "------------------------------------------------------------------\n";

    double totalAmount = 0.0;
    Book* current = head;
    while (current) {
        std::cout << std::left << std::setw(5) << current->id << std::setw(30) << current->title << std::setw(25) << current->author << std::setw(10) << std::fixed << std::setprecision(2) << current->price << std::endl;
        totalAmount += current->price;
        current = current->next;
    }
    std::cout << "\nTotal Amount Spent: $" << std::fixed << std::setprecision(2) << totalAmount << std::endl;
}

int main() {
    Book* inventory = loadBooksFromFile("books.txt");
    if (!inventory) {
        return 1;
    }
    Book* userCollection = 0;

    int choice;
    do {
        std::cout << "\nOptions:\n";
        std::cout << "0. Generate Summary Report\n";
        std::cout << "1. Add Book to Collection\n";
        std::cout << "2. Remove Book from Collection\n";
        std::cout << "3. Display Book Inventory\n";
        std::cout << "Enter your choice (0-3): ";
        std::cin >> choice;

        switch (choice) {
            case 0:
                displayCollectionAndReport(userCollection);
                break;
            case 1: {
                int bookId;
                std::cout << "Enter Book ID to add: ";
                std::cin >> bookId;
                Book* bookToAdd = findBook(inventory, bookId);
                if (bookToAdd) {
                    addBook(userCollection, createBookNode(bookToAdd->id, bookToAdd->title, bookToAdd->author, bookToAdd->price));
                    std::cout << "Book added to collection.\n";
                } else {
                    std::cout << "Book not found in inventory.\n";
                }
                break;
            }
            case 2: {
                int bookId;
                std::cout << "Enter Book ID to remove: ";
                std::cin >> bookId;
                removeBook(userCollection, bookId);
                std::cout << "Book removed from collection.\n";
                break;
            }
            case 3:
                displayInventory(inventory);
                break;
            default:
                if (choice != 0) {
                    std::cout << "Invalid choice.\n";
                }
                break;
        }
    } while (choice != 0);

    // Free allocated memory
    Book* current = inventory;
    while (current) {
        Book* temp = current;
        current = current->next;
        delete temp;
    }

    current = userCollection;
    while (current) {
        Book* temp = current;
        current = current->next;
        delete temp;
    }

    return 0;
}
