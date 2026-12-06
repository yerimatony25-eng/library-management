#ifndef BOOK_H
#define BOOK_H

#include <iosfwd>
#include <string>

// A paper book with a loan status. All attributes are private; the class is
// designed to be extended (virtual destructor and virtual methods).
class Book {
public:
    // Throws std::invalid_argument if the title/author is blank, contains ';'
    // or is too long, or if the year is not strictly positive.
    Book(const std::string& title, const std::string& author, int year);
    Book(const Book&) = default;
    Book& operator=(const Book&) = default;
    virtual ~Book();

    // Read-only access to the attributes.
    const std::string& getTitle() const;
    const std::string& getAuthor() const;
    int getYear() const;
    bool isBorrowed() const;
    std::string getStatusText() const;  // "Available" or "Borrowed"

    // Return true on success. On failure the state is unchanged and the
    // reason is displayed.
    bool borrow();
    bool giveBack();

    // Overridden by EBook.
    virtual std::string typeName() const;
    virtual void display(std::ostream& os) const;  // one line, no line break
    virtual std::string toFileLine() const;        // one line of library.txt

    // Shared validation rule for title and author. Throws std::invalid_argument.
    static void validateText(const std::string& value, const std::string& fieldName);

protected:
    // "title;author;year;status", reused by the derived class.
    std::string commonFileFields() const;

private:
    std::string title_;
    std::string author_;
    int year_;
    bool borrowed_;
};

#endif
