#ifndef DWH_SRC_DBCONNECTION_H
#define DWH_SRC_DBCONNECTION_H

#include "db_items.h"

#include <pqxx/pqxx>
#include <vector>
#include <string>

/**
 * Handles connection to a database and transactions
 */

class DBConnection
{
    private:
        pqxx::connection conn;
    public:
        DBConnection( std::string password );
        void DBMakeConnection (std::string password);
        void closeConnection();

        void loadSales( std::vector<Sale> sales );
        //void loadProducts();
        //void loadCustomers();
        //void loadTime();
};

#endif
