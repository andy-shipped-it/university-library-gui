
#ifndef RENTAL_H
#define RENTAL_H

#include <string>
#include <fstream>

class Rental {
    public:
        Rental(std::string bookId = "", std::string customerId = "", std::string rentedDate = "", std::string returnDate = "")
            : book(bookId), customer(customerId), rentedAt(rentedDate), returnedAt(returnDate) {}

        std::string getBookId() const { return book; }

        std::string getCustomerId() const { return customer; }

        std::string getRentedAt() const { return rentedAt; }

        std::string getReturnedAt() const { return returnedAt; }

        void save(std::ofstream& out) const;

        void load(std::ifstream& in);
    private:
        std::string book, customer, rentedAt, returnedAt;
};

#endif
