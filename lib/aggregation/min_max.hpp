#pragma  once

#include <vector>
#include "../../lib/lattice_storage/lattice_storage.hpp"


template <FixedString Name, typename T,  typename ...Cols>
std::optional<T> Min(Table<Cols...> const& table){
  constexpr auto value = find_column_index<Name, 0, Cols...>::value;
  const auto& column = std::get<value>(table.columns);
  const auto& col = column.column;
  if(col.size() == 0){
    std::optional<T> empty;
    return empty;
  }else{
    std::optional<T>min = *std::min_element(col.begin(), col.end());
    return  min;
  }
}

template <FixedString Name, typename  T, typename  ...Cols>
std::optional<T> Max(Table<Cols...> const& table){
  constexpr auto value = find_column_index<Name, 0, Cols...>::value;
  const auto& column = std::get<value>(table.columns);
  const auto& col = column.column;
  if(col.size() == 0){
    std::optional<T> empty;
    return empty;
  }else{
    std::optional<T>max = *std::max_element(col.begin(), col.end());
    return  max;
  }
}
