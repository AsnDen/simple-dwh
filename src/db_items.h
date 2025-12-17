#ifndef DWH_SRC_DB_ITEMS_H
#define DWH_SRC_DB_ITEMS_H

#include <string>

/**
 * Database items
 */

struct Sale {
    int sale_id;
    std::string sale_date;
    int product_id;
    int customer_id;
    int quantity;
    double amount;

    Sale();
};

struct Product {
    int product_id;
    std::string product_name;
    std::string category;
    double price;

    Product();
};

struct Customer {
    int customer_id;
    std::string customer_name;
    std::string region;

    Customer();
};

#endif
