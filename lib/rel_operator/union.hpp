#pragma once
#include <iostream>
#include <tuple>
#include <ranges>
#include "../../lib/lattice_storage/lattice_storage.hpp"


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
    constexpr bool name_matches = ((RightCols::columnName() == l_name) || ...);

    if constexpr (name_matches){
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
auto UnionU1(const SingleTable& table){
  return  table;
}

//recurction
template <typename Head, typename ...Rest>
auto UnionU1(const Head& head, const Rest&... tail){
  auto tail_unioned = UnionU1(tail...) ;
  return union_tables(head, tail_unioned);
}
  
