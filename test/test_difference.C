#include <iostream>
#include <tuple>
#include <ranges>
#include "../lib/lattice_storage/lattice_storage.hpp"
#include <set>
#include "../lib/rel_operator/difference.hpp"
using std::cout;
using std::endl;

  





int main(void){
  cout << "Working with difference" <<endl;
  Table<Column<"name", std::string>, Column<"id", int>> l_table;
  Table<Column<"name", std::string>, Column<"id", int>> r_table;

  l_table.insert_row("Jenia", 1);
  l_table.insert_row("Kirill", 2);
  l_table.insert_row("Sveta", 3);
  r_table.insert_row("Kirill", 2);
  r_table.insert_row("Straustroup", 4);
  r_table.insert_row("Sveta", 3);

  
  //  DifferenceD1(l_table,wrong_table);
  auto diffed_tables = DifferenceD1(l_table,r_table);

  assert(std::get<0>(diffed_tables.columns).column.size()==1);
 


  //   auto wrongly_united_tables = DifferenceD1(l_table, wrong_table_size);
  //  auto wrongly_united_tables = DifferenceD1(l_table, wrong_table_type);
}
