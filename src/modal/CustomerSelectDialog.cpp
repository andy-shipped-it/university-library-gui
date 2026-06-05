#include "CustomerSelectDialog.h"

CustomerSelectDialog::CustomerSelectDialog(const std::vector<Customer>& customers) {
    customersPtr = &customers;
    window = new Fl_Window(300, 300, "Kunde auswählen");
    list = new Fl_Browser(20, 20, 260, 200);
    list->type(FL_HOLD_BROWSER);
    cancelButton = new Fl_Button(100, 240, 100, 30, "Abbrechen");

    for (const Customer& c : customers) {
        list->add(c.getName().c_str());
    }

    list->callback(onSelect, this);
    cancelButton->callback(onCancel, this);
    window->end();
}

void CustomerSelectDialog::show() {
    selected = nullptr;
    window->set_modal();
    window->show();
    while (window->shown()) Fl::wait();
}

void CustomerSelectDialog::onCancel(Fl_Widget*, void* userdata) {
    auto* dlg = (CustomerSelectDialog*)userdata;
    dlg->selected = nullptr;
    dlg->window->hide();
}

void CustomerSelectDialog::onSelect(Fl_Widget*, void* userdata) {
    auto* dlg = (CustomerSelectDialog*)userdata;
    int idx = dlg->list->value();
    if (idx >= 1 && idx <= dlg->customersPtr->size()) {
        dlg->selected = &dlg->customersPtr->at(idx - 1);
        dlg->window->hide();
    }
}

const Customer* CustomerSelectDialog::getSelected() const {
    return selected;
}
