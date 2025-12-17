#include <iostream>
#include "secrets.h"

int main()
{
    std::cout << "Hey ";
    std::cout << loadSecret( "secrets.env", "DB_PASSWORD" );
    return 0;
}
