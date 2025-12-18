#include "file_parser.h"
#include "db_items.h"

#include <string>
#include <vector>
#include <sstream>
#include <fstream>

FileParser::FileParser()
{
}

template <fileStream T>
void FileParser::checkFileOpen( T &file )
{
    if( !file.is_open() ) {
        std::runtime_error( "Error while opening a file" );
    }
}

Sale FileParser::parseSaleString( const std::string &line )
{
    std::stringstream ss{line};

    Sale sale{};
    std::string temp{};

    std::getline( ss, temp, ',' );
    sale.sale_id = std::stoi( temp );

    std::getline( ss, sale.sale_date, ',' );

    std::getline( ss, temp, ',' );

    sale.product_id = std::stoi( temp );

    std::getline( ss, temp, ',' );
    sale.customer_id = std::stoi( temp );

    std::getline( ss, temp, ',' );
    sale.quantity = std::stoi( temp );

    std::getline( ss, temp, ',' );
    sale.amount = std::stod( temp );

    return sale;
}

std::vector<Sale> FileParser::getSales()
{
    const std::string file_name{"sales.csv"};
    std::vector<Sale> sales{};

    std::ifstream file{file_name};

    checkFileOpen( file );

    std::string line{};

    // Read header line
    std::getline( file, line );

    while( std::getline( file, line ) ) {
        sales.push_back( parseSaleString( line ) );
    }

    return sales;
}

Product FileParser::parseProductString( const std::string &line )
{
    std::stringstream ss{line};

    Product product{};
    std::string temp{};

    std::getline( ss, temp, ',' );
    product.product_id = std::stoi( temp );

    std::getline( ss, product.product_name, ',' );

    std::getline( ss, product.category, ',' );

    std::getline( ss, temp, ',' );
    product.price = std::stod( temp );

    return product;
}

std::vector<Product> FileParser::getProducts()
{
    const std::string file_name{"products.csv"};
    std::vector<Product> products{};

    std::ifstream file{file_name};

    checkFileOpen( file );

    std::string line{};

    // Read header line
    std::getline( file, line );

    while( std::getline( file, line ) ) {
        products.push_back( parseProductString( line ) );
    }

    return products;
}

Customer FileParser::parseCustomerString( const std::string &line )
{
    std::stringstream ss{line};

    Customer customer{};
    std::string temp{};

    std::getline( ss, temp, ',' );
    customer.customer_id = std::stoi( temp );

    std::getline( ss, customer.customer_name, ',' );

    std::getline( ss, customer.region, ',' );

    return customer;
}

std::vector<Customer> FileParser::getCustomers()
{
    const std::string file_name{"customers.csv"};
    std::vector<Customer> customers{};

    std::ifstream file{file_name};

    checkFileOpen( file );

    std::string line{};

    // Read header line
    std::getline( file, line );

    while( std::getline( file, line ) ) {
        customers.push_back( parseCustomerString( line ) );
    }

    return customers;
}

std::string FileParser::loadDBPassword( std::string file_path,
                                        std::string param )
{
    std::fstream file{ file_path, std::ios::in };

    checkFileOpen( file );

    std::string line{};
    while( std::getline( file, line ) ) {
        if( line.starts_with( param ) ) {
            size_t pos {line.find_last_of( '=' )};
            if( pos != std::string::npos ) {
                return line.substr( pos + 1 );
            }
        }
    }

    return "";
}
