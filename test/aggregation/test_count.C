#include "../../lib/aggregation/count.hpp"
#include <iostream>
#include "../../lib/rel_operator/select_indices.hpp"
#include <assert.h>

int main(void){
  Table<Column<"id", int>, Column<"name", std::string> > users;
  users.insert_row(1,"Kirill");
  users.insert_row(2,"Zenia");
  auto count  = Count(users);
  assert(count == 2);
  auto res =  select<"id">(users, 1);
  count = Count(select<"name">(users, "Zenia"));
  assert(count == 1);
  
}
