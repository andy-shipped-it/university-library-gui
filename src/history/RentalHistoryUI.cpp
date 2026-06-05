#include "Book.h"
#include "Customer.h"
#include <fstream>
#include <sstream>

#include "RentalHistoryUI.h"

RentalHistoryUI::RentalHistoryUI(int x, int y, int w, int h, const char* label)
    : Fl_Group(x, y, w, h, label)
{
    list = new Fl_Browser(x + 20, y + 20, w - 40, h - 40);
    list->textsize(14);
    loadAndShow();
    end();
}

void RentalHistoryUI::loadAndShow() {
    list->clear();

    // Load all rentals
    std::vector<Rental> rentals;
    std::ifstream rfile("bin/rentals/rentals.dat", std::ios::binary);
    while (rfile.peek() != EOF) {
        Rental r; r.load(rfile);
        if (rfile) rentals.push_back(r);
    }
    rfile.close();

    // Load books
    std::vector<Book> books;
    std::ifstream bfile("bin/books/books.dat", std::ios::binary);
    while (bfile.peek() != EOF) {
        Book b; b.load(bfile);
        if (bfile) books.push_back(b);
    }
    bfile.close();

    // Load customers
    std::vector<Customer> customers;
    std::ifstream cfile("bin/customers/customers.dat", std::ios::binary);
    while (cfile.peek() != EOF) {
        Customer c; c.load(cfile);
        if (cfile) customers.push_back(c);
    }
    cfile.close();

    // Match Books and Customers to Rental and display
    for (const Rental& r : rentals) {
        // Book or Customer could not be found (may have been deleted by user)
        std::string bookTitle = "'Unknown Book'";
        std::string customerName = "'Unknown Customer'";

        for (const Book& b : books)
            if (b.getId() == r.getBookId()) bookTitle = b.getTitle();

        for (const Customer& c : customers)
            if (c.getId() == r.getCustomerId()) customerName = c.getName();

        std::stringstream line;
        line << bookTitle << " an " << customerName << " am " << r.getRentedAt();

        if (!r.getReturnedAt().empty())
            line << " (zurück am " << r.getReturnedAt() << ")";
        else
            line << " (verliehen)";

        list->add(line.str().c_str());
    }
}

