#include "CustomerUI.h"
#include <FL/fl_ask.H>
#include <fstream>
#include <sys/stat.h>
#include <algorithm>
#include <iostream>

#include "../../include/util/UUID.h"
#include "util/Date.h"

const std::string CUSTOMER_PATH = "bin/customers/customers.dat";

CustomerUI::CustomerUI(int x, int y, int w, int h, const char* label) : Fl_Group(x, y, w, h, label) {
    // create folders for our binary files
    mkdir("bin", 0777); mkdir("bin/customers", 0777);

    // create UI elements
    inputName = new Fl_Input(x + 100, y + 10, 300, 25, "Name:");
    inputEmail = new Fl_Input(x + 100, y + 40, 300, 25, "E-Mail:");
    inputAddress = new Fl_Input(x + 100, y + 70, 300, 25, "Adresse:");
    addButton = new Fl_Button(x + 100, y + 150, 80, 30, "Hinzufügen");
    editButton = new Fl_Button(x + 190, y + 150, 80, 30, "Bearbeiten");
    deleteButton = new Fl_Button(x + 280, y + 150, 80, 30, "Löschen");
    list = new Fl_Browser(x + 20, y + 200, w - 40, h - 120, "Kunden:");
    list->type(FL_HOLD_BROWSER);

    // UI actions
    addButton->callback([](Fl_Widget*, void* u) { ((CustomerUI*)u)->add(); }, this);
    editButton->callback([](Fl_Widget*, void* u) { ((CustomerUI*)u)->edit(); }, this);
    deleteButton->callback([](Fl_Widget*, void* u) { ((CustomerUI*)u)->remove(); }, this);
    list->callback([](Fl_Widget*, void* u) {
        CustomerUI* ui = (CustomerUI*)u;
        int sel = ui->list->value();
        if (sel >= 1 && sel <= ui->customers.size()) {
            const Customer& c = ui->customers[sel - 1];
            ui->selectedId = c.getId();
            ui->inputName->value(c.getName().c_str());
            ui->inputEmail->value(c.getEmail().c_str());
            ui->inputAddress->value(c.getAddress().c_str());
        }
    }, this);

    load();
    refresh();
    end();
}

void CustomerUI::load() {
    customers.clear();
    std::ifstream file(CUSTOMER_PATH, std::ios::binary);
    while (file.peek() != EOF) {
        Customer c; c.load(file);
        if (file) customers.push_back(c);
    }
    file.close();
}

void CustomerUI::save() {
    std::ofstream file(CUSTOMER_PATH, std::ios::binary | std::ios::trunc);
    for (const Customer& c : customers) c.save(file);
    file.close();
}

void CustomerUI::refresh() {
    list->clear();
    for (const Customer& c : customers)
        list->add(c.getName().c_str());
}

void CustomerUI::add() {
    std::string id = generateUUID();
    std::string name = inputName->value();
    std::string email = inputEmail->value();
    std::string address = inputAddress->value();

    if (name.empty() || email.empty() || address.empty()) {
        fl_alert("Bitte alle Felder ausfüllen.");
        return;
    }

    std::string createdAt = getCurrentDate();
    customers.emplace_back(id, name, createdAt, email, address);
    save();
    refresh();
    inputName->value("");
    inputEmail->value("");
    inputAddress->value("");
    selectedId.clear();
}

void CustomerUI::edit() {
    int sel = list->value();
    if (sel < 1 || sel > customers.size()) {
        fl_alert("Kein Kunde ausgewählt.");
        return;
    }

    std::string name = inputName->value();
    std::string email = inputEmail->value();
    std::string address = inputAddress->value();

    if (name.empty() || email.empty() || address.empty()) {
        fl_alert("Bitte alle Felder ausfüllen.");
        return;
    }

    Customer& c = customers[sel - 1];
    c.setName(name);
    c.setEmail(email);
    c.setAddress(address);

    save();
    refresh();
    inputName->value("");
    inputEmail->value("");
    inputAddress->value("");
    selectedId.clear();
}

void CustomerUI::remove() {
    if (selectedId.empty()) {
        fl_alert("Kein Kunde ausgewählt.");
        return;
    }

    if (fl_choice("Kunde wirklich löschen?", "Nein", "Ja", nullptr) != 1)
        return;

    customers.erase(std::remove_if(customers.begin(), customers.end(),
                    [this](const Customer& c) { return c.getId() == selectedId; }),
                    customers.end());

    save();
    refresh();
    inputName->value("");
    selectedId.clear();
}
