#pragma once

#include "../../lib/lattice_storage/lattice_storage.hpp"
#include <inttypes.h>
#include <execution>
#include <numeric>

#include <cstddef>
template <FixedString TargetName, Summable T, typename  ...Cols   >
T Sum(Table<Cols...>const& table){
  
  constexpr auto value = find_column_index<TargetName, 0, Cols...>::value;
  const auto& column = std::get<value>(table.columns);
  const auto& col = column.column;
  using ColumnType  = std::remove_cvref_t<decltype(col)>::value_type;
  static_assert(Summable<ColumnType> );
  
  return std::reduce(col.begin(),col.end(),T{});
}
