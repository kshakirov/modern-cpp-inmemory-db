#pragma once

#include "../lattice_storage/lattice_storage.hpp"

#include <cstddef>
#include <tuple>
#include <vector>
#include <ranges>


const int LIMIT = 10;
using RowIndices = std::vector<std::size_t>;


// First stage of relational selection: return the positions of all rows whose
// value in TargetName matches `value`. The algorithm is intentionally left for
// the selection experiment.

template<FixedString TargetName, typename... Cols, typename T>
RowIndices select_indices(const Table<Cols...>& table, const T& val){
  constexpr auto value = find_column_index<TargetName, 0, Cols...>::value;
  const auto& column = std::get<value>(table.columns);
  const auto& col = column.column;
  //    auto it = std::find(col.begin(), col.end(), val);
  RowIndices indices;
  auto it = col.begin();
  while ((it = std::find(it,col.end(),val))!= col.end()) {
    indices.push_back(std::distance(col.begin(),it));
    it++;
  }
  return indices;

}

template<typename... Cols>
void materialize(const Table<Cols...>& original_table, Table<Cols...>& result_table, const RowIndices& indices){
  template for (constexpr auto i : std::views::iota(0uz, std::tuple_size_v<decltype(original_table.columns)>)) {
    const auto& old_col = std::get<i>(original_table.columns);
    auto& new_col = std::get<i>(result_table.columns);
    for (auto idx : indices) {
      new_col.column.push_back(old_col.column.at(idx));
    }
  }
}

template<FixedString TargetName, typename... Cols, typename T>
Table<Cols...> select(const Table<Cols...>& table, const T& val){
  auto indices = select_indices<TargetName>(table, val);
  Table<Cols...> table2;
  materialize(table, table2, indices);
  return table2;
}




template<FixedString TargetName, typename... Cols, typename T>
std::tuple<RowIndices, size_t> select_batch_indices(const Table<Cols...>& table, const T& val, int offset){
  constexpr auto value = find_column_index<TargetName, 0, Cols...>::value;
  const auto& column = std::get<value>(table.columns);
  const auto& col = column.column;
  //    auto it = std::find(col.begin(), col.end(), val);
  RowIndices indices;
  auto it = col.begin() + col.at(offset);
  size_t i = offset ;
  for (; i < col.size() && indices.size() < LIMIT;  i++){
    it = std::find(it,col.end(),val);
    indices.push_back(std::distance(col.begin(),it));
  }
  return {indices, i};
}

template<typename... Cols>
struct Cursor {
  Table<Cols...> result;
  size_t cursor;
};



template<typename... Cols>
void fetch(const Table<Cols...>& original_table, Table<Cols...>& result_table, const RowIndices& indices){
  template for (constexpr auto i : std::views::iota(0uz, std::tuple_size_v<decltype(original_table.columns)>)) {
    const auto& old_col = std::get<i>(original_table.columns);
    auto& new_col = std::get<i>(result_table.columns);
    for (auto idx : indices) {
      new_col.column.push_back(old_col.column.at(idx));
    }
  }
}

