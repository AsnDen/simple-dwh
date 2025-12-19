#include "db_items.h"

#include <iostream>
#include <iomanip>

Sale::Sale()
    : sale_id{-1},
      sale_date{"0000-00-00"},
      product_id{-1},
      customer_id{-1},
      quantity{-1},
      amount{-1.0}
{
}

Product::Product()
    : product_id{-1},
      product_name{"NONE"},
      category{"NONE"},
      price{-1.0}
{
}

Customer::Customer()
    : customer_id{-1},
      customer_name{"NONE"},
      region{"NONE"}
{
}

Category::Category()
    : name{"NONE"},
      total_sales{-1.0}
{
}

void Category::print()
{
    std::cout << std::setw( 20 ) << name
              << std::setw( 10 ) << total_sales << '\n';
}

Region::Region()
    : name{"NONE"},
      num_of_sales{-1.0}
{
}

void Region::print()
{
    std::cout << std::setw( 20 ) << name
              << std::setw( 10 ) << num_of_sales << '\n';
}

Date::Date()
    : year{0},
      month{0},
      average{0.0}
{
}

void Date::print()
{
    std::cout << std::setw( 5 ) << year
              << std::setw( 6 ) << month
              << std::setw( 12 ) << std::setprecision( 12 )
              << average << '\n';
}
