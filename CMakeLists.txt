cmake_minimum_required(VERSION 3.10)
project(LibraryApp)

set(CMAKE_CXX_STANDARD 17)

# Dynamisch FLTK-Pfad per brew holen
if(APPLE)
    execute_process(
            COMMAND brew --prefix fltk
            OUTPUT_VARIABLE FLTK_PREFIX
            OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    set(CMAKE_INCLUDE_PATH "${FLTK_PREFIX}/include")
    set(CMAKE_LIBRARY_PATH "${FLTK_PREFIX}/lib")
endif()

# FLTK suchen
find_package(FLTK REQUIRED)

# Includes und Executable
include_directories(include ${FLTK_INCLUDE_DIR})
add_executable(LibraryApp
        src/main.cpp
        src/MainWindow.cpp
        src/library/Book.cpp
        src/library/LibraryUI.cpp
        src/customers/Customer.cpp
        src/customers/CustomerUI.cpp
        src/history/Rental.cpp
        include/CustomerSelectDialog.h
        src/modal/CustomerSelectDialog.cpp
        include/util/Date.h
        include/RentalHistoryUI.h
        src/history/RentalHistoryUI.cpp
)

# FLTK-Bibliotheken linken
target_link_libraries(LibraryApp PRIVATE ${FLTK_LIBRARIES})

