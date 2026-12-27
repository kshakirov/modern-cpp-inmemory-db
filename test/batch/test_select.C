#include <iostream>
#include "../../lib/rel_operator/select_indices.hpp"
#include <assert.h>
#include "../../third_party/fast-cpp-csv-parser/csv.h"
#include <algorithm>
#include <chrono>
#include <optional>
#include <string>



int main (void ) {
  std::cout << "Researchinb batch volcano processing " << std::endl;
  io::CSVReader<3, io::trim_chars<' ', '\t'>,
                io::double_quote_escape<',', '"'>>
      in("data/nyc-yellow-taxi-2025/trips_1_M.csv");
  in.read_header(io::ignore_extra_column, "VendorID", "passenger_count", "trip_distance");
  int vendorId;
  std::string pass_count_text;
  std::string distance_text;
  Table<Column<"Vendorid", int>, Column<"p_count", std::optional<int>>,
        Column<"distance", double>> trips;

  
}
