#ifndef RENTAL_HISTORY_UI_H
#define RENTAL_HISTORY_UI_H

#include <FL/Fl_Group.H>
#include <FL/Fl_Browser.H>
#include <vector>
#include "Rental.h"

class RentalHistoryUI : public Fl_Group {
public:
    RentalHistoryUI(int x, int y, int w, int h, const char* label = nullptr);
    void loadAndShow();

private:
    Fl_Browser* list;
};

#endif
