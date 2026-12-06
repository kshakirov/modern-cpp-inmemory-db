#include <iostream>
#include "../../lib/aggregation/sum.hpp"
int main(void){
  std::cout << "Summing things" << std::endl;
  Table<Column<"id", int>, Column<"name", std::string> > users;
  users.insert_row(1,"Kirill");
  users.insert_row(2,"Zenia");
  int res = Sum<"id", int>(users);
  assert(res == 3);

}
