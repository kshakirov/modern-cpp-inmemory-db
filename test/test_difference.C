#include <iostream>
#include <tuple>
#include <ranges>
#include "../lib/lattice_storage/lattice_storage.hpp"
#include <set>

using std::cout;
using std::endl;





// 2 tables for each

template <typename ... LeftCols, typename... RightCols>
auto     union_tables(const Table<LeftCols...>& l_table, const Table<RightCols...>& r_table){

  const auto l_size = std::tuple_size_v<decltype(l_table.columns)>;
  const auto  r_size = std::tuple_size_v<decltype(r_table.columns)>;
  if constexpr (l_size == r_size){
    cout<<"Table columns numbers do not  match, quitting " <<endl;
    //    exit(1);
  }else {
    static_assert(false, "columns numbers  must match");
  }
  template for (const auto i : std::views::iota(0uz,l_size)){

    constexpr auto l_name = std::get<i>(l_table.columns).columnName();
    constexpr auto r_name = std::get<i>(r_table.columns).columnName();

    if constexpr (l_name == r_name){
      cout<<"Table columns names   match, quitting " <<endl;
      //exit(1);
    }else{
      static_assert(false, "both columns must be of the same type");
    }
  }

  Table<LeftCols...> result ;
  result.columns = l_table.columns;
  template for (const auto i : std::views::iota(0uz, l_size)){
    std::get<i>(result.columns).column = std::get<i>(l_table.columns).column;
   }

  std::vector<std::set<size_t>> indices;
  for (int y = 0; y < std::get<0>(result.columns).column.size();y ++){
   
    template for (const auto i : std::views::iota(0uz, l_size)){

      auto& v1 = std::get<i>(result.columns).column;
      auto& v2  = std::get<i>(r_table.columns).column;
      auto value = v1.at(y);
      std::set<size_t> ixs;
      for (size_t i = 0; i < v2.size(); ++i) {
	if (v2[i] == value) {
	  ixs.insert(i);
	  cout << "value " << value << endl;
	}
      }
      indices.push_back(ixs);
      }
  }

  cout << "size of " << indices.size() << endl;
  std::set<size_t> empty_result;
  std::vector<size_t> indices_to_remove;
  for (int k = 0; k < indices.size(); k += l_size){
    auto& s_i = indices.at(k);
    for (int l =0; l < l_size; l++){
      empty_result.clear();
      std::set_intersection(indices.at(k + l).begin(), indices.at(k + l).end(),
			    s_i.begin(), s_i.end(),
			    std::inserter(empty_result, empty_result.begin()));
    s_i = empty_result; //copy
    }
    if(s_i.size() > 0){
      indices_to_remove.push_back(k / l_size);
    }
  }
  if(indices_to_remove.size() > 0){
    std::cout << "Now we have indices " << indices_to_remove.size()<< std::endl;
   
  }
  else{ std::cout << "we dont  have indices"<< std::endl;
  }

  

  
  template for (const auto i : std::views::iota(0uz, l_size)){
    
    auto& v1 = std::get<i>(result.columns).column;
    
    auto& v2  = std::get<i>(r_table.columns).column;
    using V1 = std::remove_reference_t<decltype(v1)>;
    using V2 = std::remove_reference_t<decltype(v2)>;
    if constexpr (std::is_same_v<typename V1::value_type, typename V2::value_type>) {
      v1.insert(v1.begin(),v2.begin(),v2.end());
    // типы совпадают
    }else{
      static_assert(false, "both columns must be of the same type");
    }

   }
    
  return result;
}
//base case one table  table left the template function
template <typename SingleTable>
auto DifferenceD1(const SingleTable& table){
  return  table;
}

//recurction
template <typename Head, typename ...Rest>
auto DifferenceD1(const Head& head, const Rest&... tail){
  auto tail_unioned = DifferenceD1(tail...) ;
  return union_tables(head, tail_unioned);
}
  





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
