#include "menu.h"
#include "db_items.h"

#include <iostream>
#include <iomanip>
#include <vector>

Menu::Menu()
    : parser{},
      database{parser.loadDBPassword( "secrets.env", "DB_PASSWORD" )},
      hasStarted{true}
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
            break;
        case 2:
            loadProducts();
            break;
        case 3:
            loadCustomers();
            break;
        case 4:
            showCategorySales();
            break;
        case 5:
            showRegionSales();
            break;
        case 6:
            showAverageCheck();
            break;
        case 7:
            closeMenu();
            break;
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
    std::vector<Sale> sales{parser.getSales()};

    database.loadSales( sales );
}

void Menu::loadProducts()
{
    std::vector<Product> products{parser.getProducts()};

    database.loadProducts( products );
}

void Menu::loadCustomers()
{

    std::vector<Customer> customers{parser.getCustomers()};

    database.loadCustomers( customers );
}

void Menu::showCategorySales()
{
    std::vector<Category> categories {database.getTotalSalesPerCategory()};

    std::cout << std::left;
    std::cout << std::setw( 20 ) << "Category"
              << std::setw( 10 ) << "Total sales " << '\n';

    for( Category category : categories ) {
        category.print();
    }

    std::cout << std::right;

}

void Menu::showRegionSales()
{
    std::vector<Region> regions {database.getNumOfSalesPerRegion()};

    std::cout << std::left;
    std::cout << std::setw( 20 ) << "Region"
              << std::setw( 10 ) << "Number of sales " << '\n';

    for( Region region : regions ) {
        region.print();
    }

    std::cout << std::right;
}

void Menu::showAverageCheck()
{
    std::vector<Date> dates {database.getAveragePricePerMonth()};

    std::cout << std::left;
    std::cout << std::setw( 5 ) << "Year"
              << std::setw( 6 ) << "Month"
              << std::setw( 12 ) << "Average" << '\n';

    for( Date date : dates ) {
        date.print();
    }

    std::cout << std::right;
}
