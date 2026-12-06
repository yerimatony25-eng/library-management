#ifndef EBOOK_H
#define EBOOK_H

#include "Book.h"

// An e-book is a Book with a file size in MB. Title, author, year and loan
// status are inherited, not redeclared.
class EBook : public Book {
public:
    // Throws std::invalid_argument (see Book) or if sizeMB is not strictly positive.
    EBook(const std::string& title, const std::string& author, int year, double sizeMB);

    double getSizeMB() const;

    // Simulation only: displays messages, no file transfer, loan status unchanged.
    void download() const;

    std::string typeName() const override;
    void display(std::ostream& os) const override;
    std::string toFileLine() const override;

private:
    double sizeMB_;
};

#endif
