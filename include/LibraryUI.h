#ifndef LIBRARY_UI_H
#define LIBRARY_UI_H

#include <FL/Fl_Group.H>
#include <FL/Fl_Input.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Browser.H>
#include <vector>
#include "Book.h"
#include "Rental.h"

class LibraryUI : public Fl_Group {
public:
    LibraryUI(int x, int y, int w, int h, const char* label = 0);

private:
    // Input fields
    Fl_Input *inputTitle;
    Fl_Input *inputAuthor;
    Fl_Input *inputPublisher;
    Fl_Input *inputIsbn;
    Fl_Input *inputCreatedAt;
    Fl_Input *inputPrice;
    Fl_Input *inputCopyNumber;
    Fl_Input *inputMaxLoanDays;

    // Buttons
    Fl_Button *addButton;
    Fl_Button *editButton;
    Fl_Button *deleteButton;
    Fl_Button *rentButton;
    Fl_Button *returnButton;

    // List
    Fl_Browser *list;

    // Data
    std::vector<Book> books;
    std::vector<Rental> currentRentals;

    std::string selectedId;

    // Methods
    void load();
    void save();
    void refresh();
    void add();
    void edit();
    void remove();

    void loadRentals();
    void rent();
    void returnBook();
};

#endif
