#include "EBook.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
const double MAX_SIZE_MB = 1000000.0;

std::string formatSize(double sizeMB) {
    std::ostringstream text;
    text << std::setprecision(10) << sizeMB;  // 3.2 -> "3.2"
    return text.str();
}
}

EBook::EBook(const std::string& title, const std::string& author, int year, double sizeMB)
    : Book(title, author, year), sizeMB_(sizeMB) {
    // "!(x > 0)" also rejects NaN.
    if (!(sizeMB_ > 0.0) || sizeMB_ > MAX_SIZE_MB) {
        throw std::invalid_argument("Size must be a number greater than 0 MB (maximum 1000000 MB).");
    }
}

double EBook::getSizeMB() const { return sizeMB_; }

void EBook::download() const {
    std::cout << "Downloading '" << getTitle() << "' (" << formatSize(sizeMB_) << " MB)...\n";
    std::cout << "Download complete (simulation: no file was transferred).\n";
}

std::string EBook::typeName() const { return "E-book"; }

void EBook::display(std::ostream& os) const {
    Book::display(os);
    os << " | Size: " << formatSize(sizeMB_) << " MB";
}

std::string EBook::toFileLine() const {
    return "EBOOK;" + commonFileFields() + ";" + formatSize(sizeMB_);
}
