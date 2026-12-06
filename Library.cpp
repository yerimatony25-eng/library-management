#include "Library.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
template <typename T>
void printList(const std::vector<T>& items) {
    if (items.empty()) {
        std::cout << "  (no item)\n";
        return;
    }
    for (std::size_t i = 0; i < items.size(); ++i) {
        std::cout << "  " << (i + 1) << ". ";
        items[i].display(std::cout);
        std::cout << '\n';
    }
}
}

bool Library::addBook(const std::string& title, const std::string& author, int year) {
    try {
        books_.push_back(Book(title, author, year));
    } catch (const std::invalid_argument& error) {
        std::cout << "Error: " << error.what() << '\n';
        return false;
    }
    std::cout << "Paper book added: '" << title << "'.\n";
    return true;
}

bool Library::addEBook(const std::string& title, const std::string& author, int year, double sizeMB) {
    try {
        ebooks_.push_back(EBook(title, author, year, sizeMB));
    } catch (const std::invalid_argument& error) {
        std::cout << "Error: " << error.what() << '\n';
        return false;
    }
    std::cout << "E-book added: '" << title << "'.\n";
    return true;
}

std::size_t Library::itemCount(Category category) const {
    return category == Category::Paper ? books_.size() : ebooks_.size();
}

void Library::displayCategory(Category category) const {
    if (category == Category::Paper) {
        std::cout << "Paper books:\n";
        printList(books_);
    } else {
        std::cout << "E-books:\n";
        printList(ebooks_);
    }
}

void Library::displayAll() const {
    if (books_.empty() && ebooks_.empty()) {
        std::cout << "The library is empty.\n";
        return;
    }
    displayCategory(Category::Paper);
    displayCategory(Category::EBook);
}

std::size_t Library::searchByAuthor(const std::string& author) const {
    std::size_t matches = 0;
    for (std::size_t i = 0; i < books_.size(); ++i) {
        if (books_[i].getAuthor() == author) {
            if (matches == 0) std::cout << "Results for author '" << author << "':\n";
            std::cout << "  Paper book no. " << (i + 1) << ": ";
            books_[i].display(std::cout);
            std::cout << '\n';
            ++matches;
        }
    }
    for (std::size_t i = 0; i < ebooks_.size(); ++i) {
        if (ebooks_[i].getAuthor() == author) {
            if (matches == 0) std::cout << "Results for author '" << author << "':\n";
            std::cout << "  E-book no. " << (i + 1) << ": ";
            ebooks_[i].display(std::cout);
            std::cout << '\n';
            ++matches;
        }
    }
    if (matches == 0) {
        std::cout << "No result: no item found for author '" << author << "'.\n";
    }
    return matches;
}

Book* Library::findItem(Category category, long long number) {
    const std::size_t count = itemCount(category);
    if (count == 0) {
        std::cout << "Error: there is no item in this category.\n";
        return nullptr;
    }
    if (number < 1 || static_cast<unsigned long long>(number) > count) {
        std::cout << "Error: invalid number " << number << ". Choose a number between 1 and "
                  << count << ".\n";
        return nullptr;
    }
    const std::size_t index = static_cast<std::size_t>(number - 1);  // displayed 1.. -> internal 0..
    if (category == Category::Paper) {
        return &books_[index];
    }
    return &ebooks_[index];
}

bool Library::borrowItem(Category category, long long number) {
    Book* item = findItem(category, number);
    if (item == nullptr || !item->borrow()) {
        return false;
    }
    std::cout << "Borrowed: '" << item->getTitle() << "' by " << item->getAuthor() << ".\n";
    return true;
}

bool Library::returnItem(Category category, long long number) {
    Book* item = findItem(category, number);
    if (item == nullptr || !item->giveBack()) {
        return false;
    }
    std::cout << "Returned: '" << item->getTitle() << "' by " << item->getAuthor() << ".\n";
    return true;
}

bool Library::save(const std::string& filename) const {
    std::ofstream out(filename.c_str(), std::ios::out | std::ios::trunc);
    if (!out) {
        std::cout << "Error: cannot write to '" << filename << "'. Nothing was saved.\n";
        return false;
    }

    // Both categories viewed as Book*: toFileLine() is virtual, so each item
    // writes its own format.
    std::vector<const Book*> all;
    for (std::size_t i = 0; i < books_.size(); ++i) all.push_back(&books_[i]);
    for (std::size_t i = 0; i < ebooks_.size(); ++i) all.push_back(&ebooks_[i]);

    for (std::size_t i = 0; i < all.size(); ++i) {
        out << all[i]->toFileLine() << '\n';
    }
    out.close();
    if (out.fail()) {
        std::cout << "Error: a problem occurred while writing '" << filename << "'.\n";
        return false;
    }
    std::cout << "Library saved to '" << filename << "' (" << all.size() << " item(s)).\n";
    return true;
}
