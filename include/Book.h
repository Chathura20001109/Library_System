#pragma once
#include <string>
#include <iostream>

enum class Genre { FICTION, NONFICTION, SCIENCE, HISTORY, TECHNOLOGY, BIOGRAPHY, FANTASY, OTHER };

std::string genreToString(Genre g);
Genre stringToGenre(const std::string &s);

class Book {
private:
    int id;
    std::string title;
    std::string author;
    std::string isbn;
    Genre genre;
    int publishYear;
    int totalCopies;
    int availableCopies;

public:
    Book(int id_, std::string title_, std::string author_, std::string isbn_, Genre genre_,
         int publishYear_, int totalCopies_);

    int getId() const;
    const std::string &getTitle() const;
    const std::string &getAuthor() const;
    const std::string &getIsbn() const;
    Genre getGenre() const;
    int getPublishYear() const;
    int getTotalCopies() const;
    int getAvailableCopies() const;

    bool isAvailable() const;
    void checkOut();  // decrements availableCopies (throws if none left)
    void checkIn();   // increments availableCopies
    void addCopies(int n);

    bool operator==(const Book &other) const; // equality by ISBN
    friend std::ostream &operator<<(std::ostream &os, const Book &b);
};
