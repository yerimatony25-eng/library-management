// Menu and user interaction only. The business logic lives in the classes.
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <string>

#include "Library.h"

namespace {

std::string trim(const std::string& text) {
    const std::string spaces = " \t\r\n";
    const std::size_t first = text.find_first_not_of(spaces);
    if (first == std::string::npos) return "";
    const std::size_t last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

// Reads a full line (spaces allowed). Returns false if the input is closed.
bool readLine(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    out = trim(line);
    return true;
}

// Whole number only: no letters, no decimals, no overflow.
bool parseWholeNumber(const std::string& text, long long& value) {
    if (text.empty()) return false;
    errno = 0;
    char* end = nullptr;
    const long long parsed = std::strtoll(text.c_str(), &end, 10);
    if (errno == ERANGE || *end != '\0') return false;
    value = parsed;
    return true;
}

bool parseYear(const std::string& text, int& year) {
    long long value = 0;
    if (!parseWholeNumber(text, value) || value > INT_MAX || value < INT_MIN) return false;
    year = static_cast<int>(value);
    return true;
}

// Decimal number such as 3.2 (a comma is accepted too). No letters, no inf/nan.
bool parseSize(const std::string& input, double& size) {
    std::string text = input;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] == ',') text[i] = '.';
    }
    if (text.empty() || text.find_first_not_of("0123456789.+-") != std::string::npos) return false;
    errno = 0;
    char* end = nullptr;
    const double parsed = std::strtod(text.c_str(), &end);
    if (errno == ERANGE || *end != '\0') return false;
    size = parsed;
    return true;
}

bool readCategory(Library::Category& category) {
    std::cout << "Category: 1) Paper book  2) E-book\n";
    std::string text;
    if (!readLine("Category: ", text)) return false;
    if (text == "1") {
        category = Library::Category::Paper;
        return true;
    }
    if (text == "2") {
        category = Library::Category::EBook;
        return true;
    }
    std::cout << "Error: the category must be 1 (paper book) or 2 (e-book).\n";
    return false;
}

void printMenu() {
    std::cout << "\n===== LIBRARY MENU =====\n"
              << "1. Add a paper book\n"
              << "2. Add an e-book\n"
              << "3. Display all items\n"
              << "4. Search by author\n"
              << "5. Borrow an item\n"
              << "6. Return an item\n"
              << "0. Save and quit\n";
}

void handleAddBook(Library& library) {
    std::string title, author, yearText;
    if (!readLine("Title: ", title) || !readLine("Author: ", author) ||
        !readLine("Year: ", yearText)) {
        return;
    }
    int year = 0;
    if (!parseYear(yearText, year)) {
        std::cout << "Error: the year must be a whole number (digits only).\n";
        return;
    }
    library.addBook(title, author, year);
}

void handleAddEBook(Library& library) {
    std::string title, author, yearText, sizeText;
    if (!readLine("Title: ", title) || !readLine("Author: ", author) ||
        !readLine("Year: ", yearText) || !readLine("Size in MB: ", sizeText)) {
        return;
    }
    int year = 0;
    if (!parseYear(yearText, year)) {
        std::cout << "Error: the year must be a whole number (digits only).\n";
        return;
    }
    double size = 0.0;
    if (!parseSize(sizeText, size)) {
        std::cout << "Error: the size must be a number, for example 3.2.\n";
        return;
    }
    library.addEBook(title, author, year, size);
}

void handleSearch(const Library& library) {
    std::string author;
    if (!readLine("Author (exact name, case-sensitive): ", author)) return;
    library.searchByAuthor(author);
}

// Borrow (true) or return (false): same dialogue, different library call.
void handleLoan(Library& library, bool borrowing) {
    Library::Category category = Library::Category::Paper;
    if (!readCategory(category)) return;

    library.displayCategory(category);
    if (library.itemCount(category) == 0) return;

    std::string numberText;
    if (!readLine("Item number: ", numberText)) return;
    long long number = 0;
    if (!parseWholeNumber(numberText, number)) {
        std::cout << "Error: the item number must be a whole number.\n";
        return;
    }
    if (borrowing) {
        library.borrowItem(category, number);
    } else {
        library.returnItem(category, number);
    }
}

// Menu choice 0..6, or -1 if the text is not a valid choice.
int parseChoice(const std::string& text) {
    long long value = 0;
    if (!parseWholeNumber(text, value) || value < 0 || value > 6) return -1;
    return static_cast<int>(value);
}

}  // namespace

int main(int argc, char* argv[]) {
    // Optional argument: output file (default library.txt).
    const std::string filename = (argc > 1) ? argv[1] : "library.txt";
    Library library;
    bool running = true;

    std::cout << "Library Management Application\n";
    while (running) {
        printMenu();
        std::string line;
        if (!readLine("Your choice: ", line)) {
            std::cout << "\nInput closed: saving and quitting.\n";
            library.save(filename);
            break;
        }

        switch (parseChoice(line)) {
            case 1:
                handleAddBook(library);
                break;
            case 2:
                handleAddEBook(library);
                break;
            case 3:
                library.displayAll();
                break;
            case 4:
                handleSearch(library);
                break;
            case 5:
                handleLoan(library, true);
                break;
            case 6:
                handleLoan(library, false);
                break;
            case 0:
                if (library.save(filename)) {
                    std::cout << "Goodbye!\n";
                    running = false;
                } else {
                    std::cout << "The data was NOT saved. Back to the menu: fix the problem "
                                 "and choose 0 again.\n";
                }
                break;
            default:
                std::cout << "Error: unknown choice. Enter a number from 0 to 6.\n";
                break;
        }
    }
    return 0;
}
