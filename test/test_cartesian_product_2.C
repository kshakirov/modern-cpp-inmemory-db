#include <iostream>
#include <tuple>
#include <ranges>
#include "../lib/lattice_storage/lattice_storage.hpp"
#include "../lib/rel_operator/cartesian_product.hpp"
//using namespace  std;

using std::string;
using std::cout;
using std::endl;



int main(void){
  cout<<"Trying to get Cartesian product to work" <<endl;
  Table<Column<"id",int>> table1 ;
  Table<Column<"name", std::string>, Column<"age", int>>  table2;
  table1.insert_row(1);
  table1.insert_row(2);
  for   (auto i : std::views::iota(0, 5)){

    table2.insert_row( std::string("kirill_") + std::to_string(toascii(i + 64)), i) ;
  }
  auto table_join = JoinC1(table1,table2);
  assert(std::tuple_size_v<decltype(table1.columns)> ==1);
  assert(std::tuple_size_v<decltype(table2.columns)> ==2);
  assert(std::get<0>(table1.columns).column.size()==2);
  assert(std::get<0>(table2.columns).column.size()==5);
  assert(std::get<1>(table2.columns).column.size()==5);
  assert(std::tuple_size_v<decltype(table_join.columns)> ==3);

  cout << "size of " << 1 << "is " <<  std::get<0>(table_join.columns).column.size()<< endl;
  cout << "size of " << 2 << "is " <<  std::get<1>(table_join.columns).column.size()<< endl;
  cout << "size of " << 3 << "is " <<  std::get<2>(table_join.columns).column.size()<< endl;
  assert(std::get<0>(table_join.columns).column.size()==10);
  assert(std::get<1>(table_join.columns).column.size()==10);
  assert(std::get<2>(table_join.columns).column.size()==10);

  // Two columns per side; duplicate rows must retain their multiplicity.
  Table<Column<"key", int>, Column<"label", string>> left;
  Table<Column<"score", int>, Column<"tag", string>> right;
  left.insert_row(1, "A");
  left.insert_row(2, "B");
  right.insert_row(7, "X");
  right.insert_row(7, "X");
  right.insert_row(9, "Y");
  const auto product = JoinC1(left, right);
  assert((std::get<0>(product.columns).column == std::vector<int>{1, 1, 1, 2, 2, 2}));
  assert((std::get<1>(product.columns).column == std::vector<string>{"A", "A", "A", "B", "B", "B"}));
  assert((std::get<2>(product.columns).column == std::vector<int>{7, 7, 9, 7, 7, 9}));
  assert((std::get<3>(product.columns).column == std::vector<string>{"X", "X", "Y", "X", "X", "Y"}));
}
