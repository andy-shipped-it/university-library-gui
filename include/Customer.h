#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <fstream>

class Customer {
public:
    Customer(std::string id = "", std::string name = "", std::string createdAt = "",
             std::string email = "", std::string address = "")
        : id(id), name(name), createdAt(createdAt), email(email), address(address) {}

    // Getters
    std::string getId() const { return id; }
    std::string getName() const { return name; }
    std::string getCreatedAt() const { return createdAt; }
    std::string getEmail() const { return email; }
    std::string getAddress() const { return address; }

    // Setters
    void setName(const std::string& newName) { name = newName; }
    void setEmail(const std::string& newEmail) { email = newEmail; }
    void setAddress(const std::string& newAddress) { address = newAddress; }

    void save(std::ofstream& out) const;
    void load(std::ifstream& in);

private:
    std::string id;
    std::string name;
    std::string createdAt;
    std::string email;
    std::string address;
};

#endif
