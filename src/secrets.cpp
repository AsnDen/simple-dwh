#include "secrets.h"

#include <string>
#include <fstream>
#include <stdexcept>

std::string loadSecret( std::string file_path, std::string param )
{
    std::fstream file{ file_path, std::ios::in };

    if( file.fail() ) {
        std::runtime_error( "Error while opening a file" );
    }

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
