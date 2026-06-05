
#include "Rental.h"

void Rental::save(std::ofstream& out) const {
    size_t lenBook = book.size(), lenCustomer = customer.size(), lenRentedAt = rentedAt.size(), lenReturnedAt = returnedAt.size();

    out.write((char*)&lenBook, sizeof(lenBook));
    out.write(book.c_str(), lenBook);

    out.write((char*)&lenCustomer, sizeof(lenCustomer));
    out.write(customer.c_str(), lenCustomer);

    out.write((char*)&lenRentedAt, sizeof(lenRentedAt));
    out.write(rentedAt.c_str(), lenRentedAt);

    out.write((char*)&lenReturnedAt, sizeof(lenReturnedAt));
    out.write(returnedAt.c_str(), lenReturnedAt);
}

void Rental::load(std::ifstream& in) {
    size_t lenBook, lenCustomer, lenRentedAt, lenReturnedAt;

    in.read((char*)&lenBook, sizeof(lenBook));
    book.resize(lenBook);
    in.read(&book[0], lenBook);

    in.read((char*)&lenCustomer, sizeof(lenCustomer));
    customer.resize(lenCustomer);
    in.read(&customer[0], lenCustomer);

    in.read((char*)&lenRentedAt, sizeof(lenRentedAt));
    rentedAt.resize(lenRentedAt);
    in.read(&rentedAt[0], lenRentedAt);

    in.read((char*)&lenReturnedAt, sizeof(lenReturnedAt));
    returnedAt.resize(lenReturnedAt);
    in.read(&returnedAt[0], lenReturnedAt);
}
