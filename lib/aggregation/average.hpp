#pragma once

#include "../../lib/lattice_storage/lattice_storage.hpp"
#include <inttypes.h>
#include <execution>
#include <numeric>



template <FixedString TargetName, Summable T, typename  ...Cols>
std::optional<T> Avg(const Table<Cols...>& table){
  constexpr auto value  = find_column_index<TargetName, 0, Cols...>::value;
  auto& columns = std::get<value>(table.columns); //
  auto& column = columns.column;
  using ColumnType = std::remove_cvref_t<decltype(column)>::value_type;
  static_assert(Summable<ColumnType>, "Not summable");
  if(column.size() > 0){
    std::optional<T> avg =  std::reduce(column.begin(), column.end(), T{}) / column.size();
    return  avg;
  }else {
    std::optional<T> empty;
    return  empty;
  }
}
