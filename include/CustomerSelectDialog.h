#ifndef CUSTOMER_SELECT_DIALOG_H
#define CUSTOMER_SELECT_DIALOG_H

#include <FL/Fl_Window.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_Button.H>
#include <vector>
#include "Customer.h"

class CustomerSelectDialog {
public:
    CustomerSelectDialog(const std::vector<Customer>& customers);
    const Customer* getSelected() const;

    void show();
private:
    Fl_Window* window;
    Fl_Browser* list;
    Fl_Button* cancelButton;
    const std::vector<Customer>* customersPtr;
    const Customer* selected = nullptr;

    static void onCancel(Fl_Widget*, void* userdata);
    static void onSelect(Fl_Widget*, void* userdata);
};

#endif
