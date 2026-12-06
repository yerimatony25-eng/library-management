#ifndef LIBRARY_H
#define LIBRARY_H

#include <cstddef>
#include <string>
#include <vector>

#include "Book.h"
#include "EBook.h"

// Holds two distinct collections (paper books and e-books) and handles all
// catalogue operations. All user-facing messages for these operations are
// produced here or in Book/EBook; main.cpp only handles the menu.
class Library {
public:
    enum class Category { Paper, EBook };

    // Return true if the item was added; otherwise display the reason.
    bool addBook(const std::string& title, const std::string& author, int year);
    bool addEBook(const std::string& title, const std::string& author, int year, double sizeMB);

    void displayAll() const;
    void displayCategory(Category category) const;

    // Exact, case-sensitive search in both categories. Returns the number of matches.
    std::size_t searchByAuthor(const std::string& author) const;

    // Items are selected by category and displayed number (starting at 1).
    bool borrowItem(Category category, long long number);
    bool returnItem(Category category, long long number);

    // Replaces the content of the file. Returns false (and says why) on failure.
    bool save(const std::string& filename) const;

    std::size_t itemCount(Category category) const;

private:
    // Validates the displayed number; returns nullptr (after displaying the error) if invalid.
    Book* findItem(Category category, long long number);

    std::vector<Book> books_;
    std::vector<EBook> ebooks_;
};

#endif
