#include "../lattice_storage/lattice_storage.hpp"
#include <iostream>
#include <inttypes.h>
#include <cstddef>
template <typename ...Cols>
size_t Count(Table<Cols...>const& table){
  auto& col = std::get<0>(table.columns);
  
  return col.column.size();
}
