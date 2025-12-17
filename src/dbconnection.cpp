#include "dbconnection.h"

#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <iostream>

DBConnection::DBConnection( std::string password )
    : conn(
          "host=localhost "
          "port=5432 "
          "dbname = dwh_db "
          "user = postgres password = "
          + password
      )
{
    if( !conn.is_open() ) {
        throw std::runtime_error( "Error while connection to a database" );
    }
    pqxx::work txn( conn );
    txn.exec( "SET lc_messages TO 'C';" );
    txn.commit();
}

void DBConnection::closeConnection()
{
    if( conn.is_open() ) {
        conn.close();
    }
}

void DBConnection::loadSales( std::vector<Sale> sales )
{

}
