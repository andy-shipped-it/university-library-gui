#include "LibraryUI.h"
#include <FL/fl_ask.H>
#include <fstream>
#include <iostream>
#include <sys/stat.h>
#include <cstdlib>

#include "Customer.h"
#include "CustomerSelectDialog.h"
#include "../../include/util/Date.h"
#include "Rental.h"
#include "../../include/util/UUID.h"

const std::string BOOKS_PATH = "bin/books/books.dat";
const std::string CUSTOMERS_PATH = "bin/customers/customers.dat";
const std::string RENTALS_PATH = "bin/rentals/rentals.dat";

LibraryUI::LibraryUI(int x, int y, int w, int h, const char* label) : Fl_Group(x, y, w, h, label) {
    mkdir("bin", 0777); mkdir("bin/books", 0777); mkdir("bin/rentals", 0777);

    int yPos = y + 10;
    inputTitle = new Fl_Input(x + 100, yPos, 300, 25, "Titel:"); yPos += 30;
    inputAuthor = new Fl_Input(x + 100, yPos, 300, 25, "Autoren:"); yPos += 30;
    inputPublisher = new Fl_Input(x + 100, yPos, 300, 25, "Verlag:"); yPos += 30;
    inputIsbn = new Fl_Input(x + 100, yPos, 300, 25, "ISBN:"); yPos += 30;
    inputPrice = new Fl_Input(x + 100, yPos, 300, 25, "Preis:"); yPos += 30;
    inputCopyNumber = new Fl_Input(x + 100, yPos, 300, 25, "Exemplar-Nr:"); yPos += 30;
    inputMaxLoanDays = new Fl_Input(x + 100, yPos, 300, 25, "Max. Ausleihtage:"); yPos += 40;

    addButton = new Fl_Button(x + 100, yPos, 80, 30, "Hinzufügen");
    editButton = new Fl_Button(x + 190, yPos, 80, 30, "Bearbeiten");
    deleteButton = new Fl_Button(x + 280, yPos, 80, 30, "Löschen"); yPos += 40;

    rentButton = new Fl_Button(x + 100, yPos, 120, 30, "Verleihen");
    returnButton = new Fl_Button(x + 230, yPos, 120, 30, "Zurückgeben"); yPos += 40;

    list = new Fl_Browser(x + 20, yPos, w - 40, h - yPos - 10, "");
    list->type(FL_HOLD_BROWSER);
    list->callback([](Fl_Widget*, void* u) {
        LibraryUI* ui = (LibraryUI*)u;
        int sel = ui->list->value();
        if (sel >= 1 && sel <= ui->books.size()) {
            const Book& b = ui->books[sel - 1];
            ui->selectedId = b.getId();
            ui->inputTitle->value(b.getTitle().c_str());
            ui->inputAuthor->value(b.getAuthor().c_str());
            ui->inputPublisher->value(b.getPublisher().c_str());
            ui->inputIsbn->value(b.getIsbn().c_str());

            // format to two decimal places
            std::ostringstream priceStream;
            priceStream << std::fixed << std::setprecision(2) << b.getPrice();
            ui->inputPrice->value(priceStream.str().c_str());

            ui->inputCopyNumber->value(std::to_string(b.getCopyNumber()).c_str());
            ui->inputMaxLoanDays->value(std::to_string(b.getMaxLoanDays()).c_str());
        }
    }, this);

    addButton->callback([](Fl_Widget*, void* u) { ((LibraryUI*)u)->add(); }, this);
    editButton->callback([](Fl_Widget*, void* u) { ((LibraryUI*)u)->edit(); }, this);
    deleteButton->callback([](Fl_Widget*, void* u) { ((LibraryUI*)u)->remove(); }, this);
    rentButton->callback([](Fl_Widget*, void* u) { ((LibraryUI*)u)->rent(); }, this);
    returnButton->callback([](Fl_Widget*, void* u) { ((LibraryUI*)u)->returnBook(); }, this);

    load(); refresh(); end();
}

void LibraryUI::add() {
    std::string id = generateUUID();
    std::string createdAt = getCurrentDate();

    float price = std::stof(inputPrice->value());
    int copy = std::stoi(inputCopyNumber->value());
    int maxDays = std::stoi(inputMaxLoanDays->value());

    books.emplace_back(
        id,
        inputTitle->value(),
        inputAuthor->value(),
        inputPublisher->value(),
        inputIsbn->value(),
        createdAt,
        price,
        copy,
        maxDays
    );

    save();
    refresh();
    inputTitle->value(""); inputAuthor->value(""); inputPublisher->value("");
    inputIsbn->value(""); inputPrice->value(""); inputCopyNumber->value("");
    inputMaxLoanDays->value(""); selectedId.clear();
}

void LibraryUI::edit() {
    if (selectedId.empty()) { fl_alert("Kein Buch ausgewählt."); return; }

    for (Book& b : books) {
        if (b.getId() == selectedId) {
            b = Book(
            selectedId,
        inputTitle->value(),
        inputAuthor->value(),
    inputPublisher->value(),
    inputIsbn->value(),
                b.getCreatedAt(),
            std::stof(inputPrice->value()),
        std::stoi(inputCopyNumber->value()),
    std::stoi(inputMaxLoanDays->value())
            );
            break;
        }
    }
    save(); refresh();
    inputTitle->value(""); inputAuthor->value(""); inputPublisher -> value(("")); inputIsbn -> value(""); inputPrice -> value(""); inputCopyNumber -> value(""); inputMaxLoanDays -> value(""); selectedId.clear();
}

void LibraryUI::remove() {
    if (selectedId.empty()) { fl_alert("Kein Buch ausgewählt."); return; }
    if (fl_choice("Buch wirklich löschen?", "Nein", "Ja", nullptr) != 1) return;
    books.erase(std::remove_if(books.begin(), books.end(), [this](const Book& b) { return b.getId() == selectedId; }), books.end());
    save(); refresh(); selectedId.clear();
}

void LibraryUI::rent() {
    if (selectedId.empty()) { fl_alert("Kein Buch ausgewählt."); return; }
    bool isRented = std::any_of(currentRentals.begin(), currentRentals.end(),
        [this](const Rental& r) { return r.getBookId() == selectedId && r.getReturnedAt().empty(); });
    if (isRented) { fl_alert("Buch ist bereits verliehen."); return; }

    std::vector<Customer> customers;
    std::ifstream file(CUSTOMERS_PATH, std::ios::binary);
    while (file.peek() != EOF) { Customer c; c.load(file); if (file) customers.push_back(c); } file.close();
    if (customers.empty()) { fl_alert("Keine Kunden vorhanden."); return; }

    CustomerSelectDialog dialog(customers);
    dialog.show();
    const Customer* selected = dialog.getSelected();
    if (!selected) return;

    Rental rental(selectedId, selected->getId(), getCurrentDate(), "");
    std::ofstream out(RENTALS_PATH, std::ios::binary | std::ios::app);
    rental.save(out); out.close(); fl_message("Verliehen."); refresh();
}

void LibraryUI::returnBook() {
    if (selectedId.empty()) { fl_alert("Kein Buch ausgewählt."); return; }
    std::vector<Rental> updated;
    bool found = false;
    std::ifstream in(RENTALS_PATH, std::ios::binary);
    while (in.peek() != EOF) {
        Rental r; r.load(in);
        if (r.getBookId() == selectedId && r.getReturnedAt().empty() && !found) {
            r = Rental(r.getBookId(), r.getCustomerId(), r.getRentedAt(), getCurrentDate());
            found = true;
        }
        updated.push_back(r);
    } in.close();
    if (!found) { fl_alert("Nicht verliehen."); return; }
    std::ofstream out(RENTALS_PATH, std::ios::binary | std::ios::trunc);
    for (const Rental& r : updated) r.save(out); out.close();
    fl_message("Zurückgegeben."); refresh();
}

void LibraryUI::loadRentals() {
    currentRentals.clear();
    std::ifstream file(RENTALS_PATH, std::ios::binary);
    while (file.peek() != EOF) {
        Rental r; r.load(file);
        if (file && r.getReturnedAt().empty()) currentRentals.push_back(r);
    } file.close();
}

void LibraryUI::load() {
    books.clear(); std::ifstream file(BOOKS_PATH, std::ios::binary);
    while (file.peek() != EOF) {
        Book b; b.load(file);
        if (file) books.push_back(b);
    } file.close(); loadRentals();
}

void LibraryUI::save() {
    std::ofstream file(BOOKS_PATH, std::ios::binary | std::ios::trunc);
    for (const Book& b : books) b.save(file); file.close();
}

void LibraryUI::refresh() {
    loadRentals();
    list->clear();

    // Load current date
    std::string todayStr = getCurrentDate();
    std::tm today{};
    std::istringstream todayStream(todayStr);
    todayStream >> std::get_time(&today, "%Y-%m-%d");

    for (const Book& b : books) {
        // Check if the book is rented and find rental info
        auto rentalIt = std::find_if(currentRentals.begin(), currentRentals.end(),
            [&b](const Rental& r) {
                return r.getBookId() == b.getId();
            });

        std::string status = " (auf Lager)";
        bool isRented = rentalIt != currentRentals.end();

        if (isRented) {
            status = " (verliehen)";

            // Check if overdue
            std::tm rentedAt{};
            std::istringstream rentedStream(rentalIt->getRentedAt());
            rentedStream >> std::get_time(&rentedAt, "%Y-%m-%d");

            std::time_t rentedTime = std::mktime(&rentedAt);
            std::time_t todayTime = std::mktime(&today);

            int daysSinceRent = static_cast<int>((todayTime - rentedTime) / (60 * 60 * 24));
            if (daysSinceRent > b.getMaxLoanDays()) {
                status += " [Überfällig]";
            }
        }

        // Combine into list entry
        std::string entry =
            b.getTitle() + " von " + b.getAuthor()
            + " | Exemplar: " + std::to_string(b.getCopyNumber())
            + status;

        list->add(entry.c_str());
    }
}
