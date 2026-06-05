#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <fstream>

class Book {
public:
    Book(std::string id = "",
         std::string title = "",
         std::string author = "",
         std::string publisher = "",
         std::string isbn = "",
         std::string createdAt = "",
         float price = 0,
         int copyNumber = 0,
         int maxLoanDays = 0);

    // Getters
    std::string getId() const { return id; }
    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    std::string getPublisher() const { return publisher; }
    std::string getIsbn() const { return isbn; }
    std::string getCreatedAt() const { return createdAt; }
    float getPrice() const { return price; }
    int getCopyNumber() const { return copyNumber; }
    int getMaxLoanDays() const { return maxLoanDays; }

    // Persistence
    void save(std::ofstream& out) const;
    void load(std::ifstream& in);

private:
    std::string id, title, author, publisher, isbn, createdAt;
    float price;
    int copyNumber, maxLoanDays;
};

#endif
