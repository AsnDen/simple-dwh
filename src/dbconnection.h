#ifndef DWH_SRC_DBCONNECTION_H
#define DWH_SRC_DBCONNECTION_H

#include <pqxx/pqxx>

/**
 * Handles connection to a database and transactions
 */

class DBConnection
{
    private:
        pqxx::connection conn;
    public:
        DBConnection();
        void closeConnection();

        void loadSales();
        void loadProducts();
        void loadCustomers();
};

#endif
