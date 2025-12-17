#ifndef DWH_SRC_MENU_H
#define DWH_SRC_MENU_H

#include "dbconnection.h"
#include "file_parser.h"

/**
 * Handles database manipulations
 * Connection, reading and writing data
 */

class Menu
{
    private:
        FileParser parser;
        DBConnection database;
        bool hasStarted;

        void makeOption();
        void loadSales();
        void loadProducts();
        void loadCustomers();
        void showCategorySales();
        void showRegionSales();
        void showAverageCheck();
        void closeMenu();

    public:
        Menu();
        bool isStarted();
        void showMainMenu();

};

#endif
