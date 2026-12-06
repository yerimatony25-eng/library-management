#include "Book.h"

#include <cctype>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
const std::size_t MAX_TEXT_LENGTH = 100;
}

void Book::validateText(const std::string& value, const std::string& fieldName) {
    bool onlySpaces = true;
    for (std::size_t i = 0; i < value.size(); ++i) {
        if (!std::isspace(static_cast<unsigned char>(value[i]))) {
            onlySpaces = false;
            break;
        }
    }
    if (onlySpaces) {
        throw std::invalid_argument(fieldName + " cannot be empty or made only of spaces.");
    }
    if (value.find(';') != std::string::npos) {
        throw std::invalid_argument(fieldName + " cannot contain a semicolon (;).");
    }
    if (value.size() > MAX_TEXT_LENGTH) {
        std::ostringstream message;
        message << fieldName << " is too long (maximum " << MAX_TEXT_LENGTH << " characters).";
        throw std::invalid_argument(message.str());
    }
}

Book::Book(const std::string& title, const std::string& author, int year)
    : title_(title), author_(author), year_(year), borrowed_(false) {
    validateText(title_, "Title");
    validateText(author_, "Author");
    if (year_ <= 0) {
        throw std::invalid_argument("Year must be a strictly positive integer.");
    }
}

Book::~Book() {}

const std::string& Book::getTitle() const { return title_; }
const std::string& Book::getAuthor() const { return author_; }
int Book::getYear() const { return year_; }
bool Book::isBorrowed() const { return borrowed_; }

std::string Book::getStatusText() const {
    return borrowed_ ? "Borrowed" : "Available";
}

bool Book::borrow() {
    if (borrowed_) {
        std::cout << "Cannot borrow '" << title_ << "': it is already borrowed.\n";
        return false;
    }
    borrowed_ = true;
    return true;
}

bool Book::giveBack() {
    if (!borrowed_) {
        std::cout << "Cannot return '" << title_ << "': it is not borrowed.\n";
        return false;
    }
    borrowed_ = false;
    return true;
}

std::string Book::typeName() const { return "Paper book"; }

void Book::display(std::ostream& os) const {
    os << typeName() << " | " << title_ << " | " << author_ << " | " << year_
       << " | " << getStatusText();
}

std::string Book::commonFileFields() const {
    std::ostringstream fields;
    fields << title_ << ';' << author_ << ';' << year_ << ';' << (borrowed_ ? 1 : 0);
    return fields.str();
}

std::string Book::toFileLine() const {
    return "BOOK;" + commonFileFields();
}
