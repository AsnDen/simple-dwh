#ifndef DWH_SRC_DBCONNECTION_H
#define DWH_SRC_DBCONNECTION_H

#include "db_items.h"

#include <pqxx/pqxx>
#include <vector>
#include <string>
#include <ctime>

/**
 * Handles connection to a database and transactions
 */

class DBConnection
{
    private:
        pqxx::connection conn;

        std::vector<std::tm> getDates( std::vector<std::string> &lines );
        std::tm parseDate( std::string &line );

    public:
        DBConnection( std::string password );
        void closeConnection();

        void loadSales( std::vector<Sale> &sales );
        void loadProducts( std::vector<Product> &products );
        void loadCustomers( std::vector<Customer> &customers );
        void loadDates( pqxx::work &txn, std::vector<std::tm> &dates );

        std::vector<Category> getTotalSalesPerCategory();
        std::vector<Region> getNumOfSalesPerRegion();
        std::vector<Date> getAveragePricePerMonth();
};

#endif
