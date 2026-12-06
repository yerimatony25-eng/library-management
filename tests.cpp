// Automated tests for the classes (steps 1 to 3 and 5 of the brief).
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Library.h"

namespace {

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        ++passed;
        std::cerr << "[PASS] " << name << '\n';
    } else {
        ++failed;
        std::cerr << "[FAIL] " << name << '\n';
    }
}

// Captures std::cout while alive, so the tests can inspect the messages.
class CaptureOutput {
public:
    CaptureOutput() : buffer_(), old_(std::cout.rdbuf(buffer_.rdbuf())) {}
    ~CaptureOutput() { std::cout.rdbuf(old_); }
    std::string str() const { return buffer_.str(); }
private:
    std::ostringstream buffer_;
    std::streambuf* old_;
};

bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

template <typename Func>
bool throwsInvalidArgument(Func func) {
    try {
        func();
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

std::vector<std::string> readLines(const std::string& filename) {
    std::vector<std::string> lines;
    std::ifstream in(filename.c_str());
    std::string line;
    while (std::getline(in, line)) lines.push_back(line);
    return lines;
}

void testBook() {
    std::cerr << "\n--- Step 1: Book ---\n";
    Book book("Voyage au phare", "Camille Laurent", 2020);
    check(!book.isBorrowed() && book.getStatusText() == "Available", "new book is available");
    check(book.getTitle() == "Voyage au phare" && book.getAuthor() == "Camille Laurent" &&
          book.getYear() == 2020, "getters return the stored data");
    check(book.borrow() && book.isBorrowed() && book.getStatusText() == "Borrowed", "borrow succeeds");
    {
        CaptureOutput capture;
        const bool second = book.borrow();
        check(!second && book.isBorrowed() && contains(capture.str(), "already borrowed"),
              "second borrow fails, state unchanged, reason reported");
    }
    check(book.giveBack() && !book.isBorrowed(), "return succeeds");
    {
        CaptureOutput capture;
        const bool second = book.giveBack();
        check(!second && !book.isBorrowed() && contains(capture.str(), "not borrowed"),
              "second return fails, state unchanged, reason reported");
    }
    std::ostringstream out;
    book.display(out);
    check(contains(out.str(), "Available") && !contains(out.str(), " 0"), "display shows status as text");
}

void testValidation() {
    std::cerr << "\n--- Validation rules ---\n";
    check(throwsInvalidArgument([] { Book b("", "A", 2000); }), "empty title rejected");
    check(throwsInvalidArgument([] { Book b("   ", "A", 2000); }), "title made of spaces rejected");
    check(throwsInvalidArgument([] { Book b("T", "  ", 2000); }), "author made of spaces rejected");
    check(throwsInvalidArgument([] { Book b("T", "A", 0); }), "year 0 rejected");
    check(throwsInvalidArgument([] { Book b("T", "A", -5); }), "negative year rejected");
    check(throwsInvalidArgument([] { Book b("A;B", "A", 2000); }), "semicolon in title rejected");
    check(throwsInvalidArgument([] { Book b("T", "A;B", 2000); }), "semicolon in author rejected");
    check(throwsInvalidArgument([] { Book b(std::string(5000, 'x'), "A", 2000); }), "very long title rejected");
    check(throwsInvalidArgument([] { EBook e("T", "A", 2000, 0.0); }), "e-book size 0 rejected");
    check(throwsInvalidArgument([] { EBook e("T", "A", 2000, -1.5); }), "negative e-book size rejected");
    check(!throwsInvalidArgument([] { Book b("Les chemins du matin", "Alex Martin", 2022); }), "valid book accepted");
}

void testEBook() {
    std::cerr << "\n--- Step 2: EBook ---\n";
    EBook ebook("Carnets du large", "Camille Laurent", 2021, 3.2);
    check(ebook.getTitle() == "Carnets du large" && ebook.getYear() == 2021 &&
          ebook.getSizeMB() == 3.2, "e-book information correct");
    std::ostringstream out;
    ebook.display(out);
    check(contains(out.str(), "E-book") && contains(out.str(), "3.2 MB") &&
          contains(out.str(), "Carnets du large"), "display shows type and size");
    const Book& asBook = ebook;  // virtual dispatch through a base reference
    std::ostringstream viaBase;
    asBook.display(viaBase);
    check(viaBase.str() == out.str() && asBook.typeName() == "E-book", "virtual methods overridden");
    {
        CaptureOutput capture;
        ebook.download();
        check(contains(capture.str(), "Downloading") && contains(capture.str(), "Download complete"),
              "download displays messages");
    }
    check(!ebook.isBorrowed(), "download does not change loan status");
    check(ebook.borrow() && ebook.isBorrowed(), "e-book can be borrowed");
    check(ebook.giveBack() && !ebook.isBorrowed(), "e-book can be returned");
    check(ebook.toFileLine() == "EBOOK;Carnets du large;Camille Laurent;2021;0;3.2", "e-book file line");
}

void fillSampleData(Library& library) {
    library.addBook("Voyage au phare", "Camille Laurent", 2020);
    library.addBook("Les chemins du matin", "Alex Martin", 2022);
    library.addEBook("Carnets du large", "Camille Laurent", 2021, 3.2);
    library.addEBook("Les jardins de demain", "Alex Martin", 2023, 4.8);
}

void testLibrary() {
    std::cerr << "\n--- Step 3: Library ---\n";
    typedef Library::Category Category;
    Library library;
    {
        CaptureOutput capture;
        library.displayAll();
        check(contains(capture.str(), "empty"), "empty library is reported");
    }
    {
        CaptureOutput capture;
        fillSampleData(library);
    }
    check(library.itemCount(Category::Paper) == 2 && library.itemCount(Category::EBook) == 2,
          "items placed in the right collections");
    {
        CaptureOutput capture;
        library.displayAll();
        const std::string text = capture.str();
        check(text.find("Paper books:") < text.find("E-books:"), "paper books listed before e-books");
        check(contains(text, "1. ") && contains(text, "2. "), "items numbered from 1");
    }
    {
        CaptureOutput capture;
        check(library.searchByAuthor("Camille Laurent") == 2, "search finds 2 items across both categories");
        check(library.searchByAuthor("Nobody") == 0 && contains(capture.str(), "No result"),
              "absent author: explicit message");
        check(library.searchByAuthor("camille laurent") == 0, "search is case-sensitive");
    }
    {
        CaptureOutput capture;
        check(library.borrowItem(Category::Paper, 1), "borrow first paper book");
        check(!library.borrowItem(Category::Paper, 1), "repeat borrow refused");
        check(library.returnItem(Category::Paper, 1), "return first paper book");
        check(!library.returnItem(Category::Paper, 1), "repeat return refused");
        check(library.borrowItem(Category::EBook, 2), "borrow second e-book");
        check(!library.borrowItem(Category::EBook, 99), "number too large refused");
        check(!library.borrowItem(Category::EBook, 0), "number 0 refused (displayed numbers start at 1)");
        check(!library.returnItem(Category::Paper, -3), "negative number refused");
        check(library.borrowItem(Category::Paper, 2), "last valid number accepted");
    }
    {
        Library empty;
        CaptureOutput capture;
        check(!empty.borrowItem(Category::Paper, 1) && contains(capture.str(), "no item"),
              "borrowing in an empty category refused");
    }
}

void testSaving() {
    std::cerr << "\n--- Step 5: saving ---\n";
    typedef Library::Category Category;
    const std::string filename = "test_output.txt";
    {
        Library empty;
        CaptureOutput capture;
        check(empty.save(filename), "saving an empty library succeeds");
    }
    check(readLines(filename).empty(), "empty library gives an empty file");

    Library library;
    {
        CaptureOutput capture;
        fillSampleData(library);
        library.borrowItem(Category::EBook, 2);
        library.save(filename);
    }
    const std::vector<std::string> lines = readLines(filename);
    check(lines.size() == 4, "file contains four lines");
    check(lines.size() == 4 &&
          lines[0] == "BOOK;Voyage au phare;Camille Laurent;2020;0" &&
          lines[1] == "BOOK;Les chemins du matin;Alex Martin;2022;0" &&
          lines[2] == "EBOOK;Carnets du large;Camille Laurent;2021;0;3.2" &&
          lines[3] == "EBOOK;Les jardins de demain;Alex Martin;2023;1;4.8",
          "lines have the correct format and statuses");
    {
        CaptureOutput capture;
        library.save(filename);
    }
    check(readLines(filename).size() == 4, "each save replaces the previous content");
    {
        CaptureOutput capture;
        check(!library.save("/nonexistent_directory_xyz/library.txt") && contains(capture.str(), "Error"),
              "unwritable location: failure reported");
    }
    std::remove(filename.c_str());
}

}  // namespace

int main() {
    testBook();
    testValidation();
    testEBook();
    testLibrary();
    testSaving();
    std::cerr << "\nResult: " << passed << " passed, " << failed << " failed.\n";
    return failed == 0 ? 0 : 1;
}
