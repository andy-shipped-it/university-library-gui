#include "Book.h"


Book::Book(
    std::string id,
    std::string title,
    std::string author,
    std::string publisher,
    std::string isbn,
    std::string createdAt,
    float price,
    int copyNumber,
    int maxLoanDays
)
: id(id),
  title(title),
  author(author),
  publisher(publisher),
  isbn(isbn),
  createdAt(createdAt),
  price(price),
  copyNumber(copyNumber),
  maxLoanDays(maxLoanDays)
{}

void Book::save(std::ofstream& out) const {
    auto writeString = [&out](const std::string& str) {
        size_t len = str.size();
        out.write((char*)&len, sizeof(len));
        out.write(str.c_str(), len);
    };

    writeString(id);
    writeString(title);
    writeString(author);
    writeString(publisher);
    writeString(isbn);
    writeString(createdAt);

    out.write((char*)&price, sizeof(price));
    out.write((char*)&copyNumber, sizeof(copyNumber));
    out.write((char*)&maxLoanDays, sizeof(maxLoanDays));
}

void Book::load(std::ifstream& in) {
    auto readString = [&in]() -> std::string {
        size_t len;
        in.read((char*)&len, sizeof(len));
        std::string str(len, '\0');
        in.read(&str[0], len);
        return str;
    };

    id = readString();
    title = readString();
    author = readString();
    publisher = readString();
    isbn = readString();
    createdAt = readString();

    in.read((char*)&price, sizeof(price));
    in.read((char*)&copyNumber, sizeof(copyNumber));
    in.read((char*)&maxLoanDays, sizeof(maxLoanDays));
}
