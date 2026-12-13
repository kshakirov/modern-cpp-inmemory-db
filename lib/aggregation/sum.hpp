#pragma once

#include "../../lib/lattice_storage/lattice_storage.hpp"
#include <inttypes.h>
#include <execution>
#include <numeric>

#include <cstddef>
template <FixedString TargetName, typename T, typename  ...Cols   >
T Sum(Table<Cols...>const& table){
  
  constexpr auto value = find_column_index<TargetName, 0, Cols...>::value;
  const auto& column = std::get<value>(table.columns);
  const auto& col = column.column;
  
  
  return std::reduce(col.begin(),col.end(),T{});
}
