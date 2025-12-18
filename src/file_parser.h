#ifndef DWH_SRC_FILEPARSER_H
#define DWH_SRC_FILEPARSER_H

#include "db_items.h"

#include <string>
#include <vector>
#include <concepts>
#include <fstream>

/**
 * Manages file pasring
 */

template <typename T>
concept fileStream = std::same_as<T, std::fstream>
                     || std::same_as<T, std::ifstream>
                     || std::same_as<T, std::ofstream>;

class FileParser
{
    private:
        template <fileStream T>
        void checkFileOpen( T &file );

        Sale parseSaleString( const std::string &line );
        Product parseProductString( const std::string &line );
        Customer parseCustomerString( const std::string &line );

    public:
        FileParser();
        std::vector<Sale> getSales();
        std::vector<Product> getProducts();
        std::vector<Customer> getCustomers();

        std::string loadDBPassword( std::string file_path, std::string param );
};

#endif
