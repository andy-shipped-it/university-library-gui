#include "Customer.h"

void Customer::save(std::ofstream& out) const {
    auto writeString = [&](const std::string& str) {
        size_t len = str.size();
        out.write((char*)&len, sizeof(len));
        out.write(str.c_str(), len);
    };

    writeString(name);
    writeString(createdAt);
    writeString(email);
    writeString(address);
}



void Customer::load(std::ifstream& in) {
    auto readString = [&]() -> std::string {
        size_t len;
        in.read((char*)&len, sizeof(len));
        std::string str(len, '\0');
        in.read(&str[0], len);
        return str;
    };

    name = readString();
    createdAt = readString();
    email = readString();
    address = readString();
}


