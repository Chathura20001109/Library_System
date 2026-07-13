#include "Book.h"
#include "Exceptions.h"
#include <iomanip>

std::string genreToString(Genre g) {
    switch (g) {
        case Genre::FICTION: return "Fiction";
        case Genre::NONFICTION: return "Non-Fiction";
        case Genre::SCIENCE: return "Science";
        case Genre::HISTORY: return "History";
        case Genre::TECHNOLOGY: return "Technology";
        case Genre::BIOGRAPHY: return "Biography";
        case Genre::FANTASY: return "Fantasy";
        default: return "Other";
    }
}

Genre stringToGenre(const std::string &s) {
    if (s == "Fiction") return Genre::FICTION;
    if (s == "Non-Fiction") return Genre::NONFICTION;
    if (s == "Science") return Genre::SCIENCE;
    if (s == "History") return Genre::HISTORY;
    if (s == "Technology") return Genre::TECHNOLOGY;
    if (s == "Biography") return Genre::BIOGRAPHY;
    if (s == "Fantasy") return Genre::FANTASY;
    return Genre::OTHER;
}

Book::Book(int id_, std::string title_, std::string author_, std::string isbn_, Genre genre_,
           int publishYear_, int totalCopies_)
    : id(id_), title(std::move(title_)), author(std::move(author_)), isbn(std::move(isbn_)),
      genre(genre_), publishYear(publishYear_), totalCopies(totalCopies_),
      availableCopies(totalCopies_) {}

int Book::getId() const { return id; }
const std::string &Book::getTitle() const { return title; }
const std::string &Book::getAuthor() const { return author; }
const std::string &Book::getIsbn() const { return isbn; }
Genre Book::getGenre() const { return genre; }
int Book::getPublishYear() const { return publishYear; }
int Book::getTotalCopies() const { return totalCopies; }
int Book::getAvailableCopies() const { return availableCopies; }

bool Book::isAvailable() const { return availableCopies > 0; }

void Book::checkOut() {
    if (availableCopies <= 0) throw BookUnavailableException(title);
    --availableCopies;
}

void Book::checkIn() {
    if (availableCopies < totalCopies) ++availableCopies;
}

void Book::addCopies(int n) {
    totalCopies += n;
    availableCopies += n;
}

bool Book::operator==(const Book &other) const { return isbn == other.isbn; }

std::ostream &operator<<(std::ostream &os, const Book &b) {
    os << std::left << std::setw(5) << b.id << std::setw(28) << b.title.substr(0, 27)
       << std::setw(18) << b.author.substr(0, 17) << std::setw(14) << genreToString(b.genre)
       << std::setw(8) << b.publishYear << std::setw(12)
       << (std::to_string(b.availableCopies) + "/" + std::to_string(b.totalCopies));
    return os;
}
