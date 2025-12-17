#include "menu.h"

#include <iostream>

Menu::Menu() : database{}, hasStarted{true}
{
}

bool Menu::isStarted()
{
    return hasStarted;
}

void Menu::showMainMenu()
{
    std::cout << "====================\n"
              << "1. Upload data from sales.csv\n"
              << "2. Upload data from products.csv\n"
              << "3. Upload data from customers.csv\n"
              << "4. Show amount of sales per category\n"
              << "5. Show amount of sales per region\n"
              << "6. Show average sheck for a month\n"
              << "7. Close program\n"
              << "Choose option: ";
    makeOption();
}

void Menu::makeOption()
{
    int inp{};
    std::cin >> inp;

    switch( inp ) {
        case 1:
            loadSales();
        case 2:
            loadProducts();
        case 3:
            loadCustomers();
        case 4:
            showCategorySales();
        case 5:
            showRegionSales();
        case 6:
            showAverageCheck();
        case 7:
            closeMenu();
        default:
            break;
    }
}

void Menu::closeMenu()
{
    hasStarted = false;
}

void Menu::loadSales()
{
    database.loadSales();
}

void Menu::loadCustomers()
{
    database.loadCustomers();
}

void Menu::loadProducts()
{
    database.loadProducts();
}
