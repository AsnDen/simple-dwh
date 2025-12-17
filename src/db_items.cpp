#include "db_items.h"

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
