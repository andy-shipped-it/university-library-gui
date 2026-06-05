#include "MainWindow.h"

#include "RentalHistoryUI.h"

MainWindow::MainWindow() {
    window = new Fl_Window(520, 520, "Bibliothek & Kundenverwaltung");
    tabs = new Fl_Tabs(10, 10, 500, 500);
    libraryTab = new LibraryUI(20, 40, 480, 460, "Bücher");
    customerTab = new CustomerUI(20, 40, 480, 460, "Kunden");
    historyTab = new RentalHistoryUI(20, 40, 480, 460, "Verlauf");
    tabs->callback([](Fl_Widget* w, void* userdata) {
        auto* win = static_cast<MainWindow*>(userdata);
        Fl_Tabs* tabs = static_cast<Fl_Tabs*>(w);
        Fl_Widget* selected = tabs->value();

        if (selected == win->historyTab) {
            win->historyTab->loadAndShow();
        }
    }, this);

    tabs->end();
    window->end();
}
void MainWindow::show() {
    window->show();
}
