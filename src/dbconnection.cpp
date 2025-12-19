#include "dbconnection.h"

#include <string>
#include <sstream>
#include <vector>
#include <iostream>
#include <ctime>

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

void DBConnection::loadSales( std::vector<Sale> &sales )
{
    try {
        pqxx::work txn( conn );

        std::vector<std::string> dates{};
        std::string lines{};
        for( Sale sale : sales ) {
            lines += "(" + std::to_string( sale.sale_id ) + ','
                     + txn.quote( sale.sale_date ) + ','
                     + std::to_string( sale.product_id ) + ','
                     + std::to_string( sale.customer_id ) + ','
                     + std::to_string( sale.quantity ) + ','
                     + std::to_string( sale.amount ) + "),\n";
            dates.push_back( sale.sale_date );
        }

        // Removes ",\n" from the end to use ";" at the end of commit
        lines.pop_back();
        lines.pop_back();

        std::vector<std::tm> pasredDates{getDates( dates )};
        loadDates( txn, pasredDates );

        txn.exec( "INSERT INTO sales_fact"
                  "(sale_id, sale_date, product_id,"
                  "customer_id, quantity, amount) "
                  "VALUES " + lines + ';' );
        txn.commit();

    } catch( const std::exception& e ) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

void DBConnection::loadDates( pqxx::work &txn, std::vector<std::tm> &dates )
{
    try {
        std::string lines{};
        const std::string weekDays[] {
            "Sunday", "Monday", "Tuesday",
            "Wednesday", "Thursday", "Friday",
            "Saturday"
        };
        const short int quarters[] {
            0, 0, // Start with jan.
            1, 1, 1,
            2, 2, 2,
            3, 3, 3,
            0, // December
        };
        for( std::tm date : dates ) {
            // + 1900 as years start with 1900
            lines += "(" + std::to_string( date.tm_year + 1900 ) + ','
                     + std::to_string( quarters[date.tm_mon] ) + ','
                     // + 1 as month are from 0 to 11
                     + std::to_string( date.tm_mon + 1 ) + ','
                     + std::to_string( date.tm_mday ) + ','
                     + txn.quote( weekDays[date.tm_wday] ) + "),\n";
        }

        // Removes ",\n" from the end to use ";" at the end of commit
        lines.pop_back();
        lines.pop_back();

        txn.exec( "INSERT INTO time_dim "
                  "(year, quarter, month, day, day_of_week) "
                  "VALUES " + lines + ';' );
        // No commit because it's sub-task

    } catch( const std::exception& e ) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

std::vector<std::tm> DBConnection::getDates
( std::vector<std::string> &lines )
{
    std::vector<std::tm> dates{};

    for( std::string line : lines ) {
        dates.push_back( parseDate( line ) );
    }

    return dates;
}

std::tm DBConnection::parseDate( std::string &line )
{
    std::tm date{};
    std::stringstream ss{line};
    ss >> std::get_time( &date, "%Y-%m-%d" );
    return date;
}

void DBConnection::loadProducts( std::vector<Product> &products )
{
    try {
        pqxx::work txn( conn );
        std::string lines{};
        for( Product product : products ) {
            lines += "(" + std::to_string( product.product_id ) + ','
                     + txn.quote( product.product_name ) + ','
                     + txn.quote( product.category ) + ','
                     + std::to_string( product.price ) + "),\n";
        }

        // Removes ",\n" from the end to use ";" at the end of commit
        lines.pop_back();
        lines.pop_back();

        txn.exec( "INSERT INTO products_dim"
                  "(product_id, product_name,"
                  "category, price) "
                  "VALUES " + lines + ';' );
        txn.commit();
    } catch( const std::exception& e ) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

void DBConnection::loadCustomers( std::vector<Customer> &customers )
{
    try {
        pqxx::work txn( conn );
        std::string lines{};
        for( Customer customer : customers ) {
            lines += "(" + std::to_string( customer.customer_id ) + ','
                     + txn.quote( customer.customer_name ) + ','
                     + txn.quote( customer.region ) + "),\n";
        }

        // Removes ",\n" from the end to use ";" at the end of commit
        lines.pop_back();
        lines.pop_back();

        txn.exec( "INSERT INTO customers_dim "
                  "(customer_id, customer_name, region) "
                  "VALUES " + lines + ';' );
        txn.commit();
    } catch( const std::exception& e ) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}


std::vector<Category> DBConnection::getTotalSalesPerCategory()
{
    std::vector<Category> categories{};

    try {
        pqxx::work txn( conn );
        pqxx::result res =
            txn.exec(
                "SELECT p.category, SUM(s.amount) AS total_sales "
                "FROM sales_fact s "
                "JOIN products_dim p ON s.product_id = p.product_id "
                "GROUP BY p.category "
                "ORDER BY total_sales DESC; " );

        for( const auto& row : res ) {
            Category category{};
            category.name = row["category"].as<std::string>();
            category.total_sales = row["total_sales"].as<double>();
            categories.push_back( category );
        }

        return categories;

    } catch( const std::exception& e ) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return {};

}

std::vector<Region> DBConnection::getNumOfSalesPerRegion()
{
    std::vector<Region> regions{};

    try {
        pqxx::work txn( conn );
        pqxx::result res =
            txn.exec(
                "SELECT c.region, COUNT(s.sale_id) AS number_of_sales "
                "FROM sales_fact s "
                "JOIN customers_dim c ON s.customer_id = c.customer_id "
                "GROUP BY c.region "
                "ORDER BY number_of_sales DESC; " );

        for( const auto& row : res ) {
            Region region{};
            region.name = row["region"].as<std::string>();
            region.num_of_sales = row["number_of_sales"].as<int>();
            regions.push_back( region );
        }

        return regions;

    } catch( const std::exception& e ) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return {};
}

std::vector<Date> DBConnection::getAveragePricePerMonth()
{
    std::vector<Date> dates{};

    try {
        pqxx::work txn( conn );
        pqxx::result res =
            txn.exec(
                "SELECT t.year, t.month, AVG(s.amount) AS average_ticket "
                "FROM sales_fact s "
                "JOIN time_dim t ON s.sale_date = "
                "MAKE_DATE(t.year, t.month, t.day) "
                "GROUP BY t.year, t.month "
                "ORDER BY t.year, t.month; " );

        for( const auto& row : res ) {
            Date date{};
            date.year = row["year"].as<int>();
            date.month = row["month"].as<int>();
            date.average = row["average_ticket"].as<double>();
            dates.push_back( date );
        }

        return dates;
    } catch( const std::exception& e ) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return {};
}
