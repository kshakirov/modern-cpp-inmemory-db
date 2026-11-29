#include <iostream>
#include <tuple>
#include <ranges>
#include "../lib/lattice_storage/lattice_storage.hpp"
#include "../lib/rel_operator/union.hpp"


using std::cout;
using std::endl;





int main(void){
  cout << "Working with union" <<endl;
  Table<Column<"name", std::string>, Column<"id", int>> l_table;
  Table<Column<"name", std::string>, Column<"id", int>> r_table;
  Table<Column<"name", std::string>, Column<"id", int>, Column<"age", int>> wrong_table_size;
  Table<Column<"name", std::string>, Column<"id", std::string>> wrong_table_type;
  l_table.insert_row("Jenia", 1);
  l_table.insert_row("Kirill", 2);
  r_table.insert_row("Stepanov", 3);
  r_table.insert_row("Straustroup", 4);
  wrong_table_size.insert_row("Petya",5,27);
  wrong_table_type.insert_row("no name", "6");
  
  //  UnionU1(l_table,wrong_table);
  auto united_tables_of_me = UnionU1(l_table,r_table);

  assert(united_tables_of_me.size() == 2);
  cout << "size "<<  std::get<0>(united_tables_of_me.columns).column.size() << endl;
  assert(std::get<0>(united_tables_of_me.columns).column.size()==4);


  //   auto wrongly_united_tables = UnionU1(l_table, wrong_table_size);
  //  auto wrongly_united_tables = UnionU1(l_table, wrong_table_type);
}
