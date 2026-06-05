
#ifndef CUSTOMER_UI_H
#define CUSTOMER_UI_H

#include <FL/Fl_Group.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Browser.H>
#include <vector>
#include "Customer.h"

class CustomerUI : public Fl_Group {
public:
    CustomerUI(int x, int y, int w, int h, const char* label = 0);
private:
    Fl_Input* inputName;
    Fl_Input* inputEmail;
    Fl_Input *inputAddress;
    Fl_Button* addButton;
    Fl_Button* editButton;
    Fl_Button* deleteButton;
    Fl_Browser* list;
    std::vector<Customer> customers;
    std::string selectedId;

    void load();
    void save();
    void refresh();
    void add();
    void edit();
    void remove();
};

#endif
