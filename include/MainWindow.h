
#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <FL/Fl_Window.H>
#include <FL/Fl_Tabs.H>
#include "LibraryUI.h"
#include "CustomerUI.h"
#include "RentalHistoryUI.h"

class MainWindow {
public:
    MainWindow();
    void show();
private:
    Fl_Window* window{};
    Fl_Tabs* tabs{};
    LibraryUI* libraryTab;
    CustomerUI* customerTab;
    RentalHistoryUI* historyTab;
};

#endif
