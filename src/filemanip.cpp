#include "filemanip.h"

#include <fstream>

template <typename T>
void checkFileOpen( T &file )
{
    if( !file.is_open() ) {
        std::runtime_error( "Error while opening a file" );
    }
}
