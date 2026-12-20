#include "../../lib/aggregation/average.hpp"
#include <iostream>
#include "../../lib/rel_operator/select_indices.hpp"
#include <assert.h>
#include "../../third_party/fast-cpp-csv-parser/csv.h"
#include <chrono>
#include <cassert>

int main(void){


  io::CSVReader<3> in("data/nyc-yellow-taxi-2025/trips_1M.csv");
  in.read_header(io::ignore_extra_column, "VendorID", "passenger_count", "trip_distance");
  int vendorId; int pass_count; double distance;
  Table<Column<"Vendorid", int>, Column<"p_count", int>, Column<"distance", double> > trips;
  auto start = std::chrono::steady_clock::now();
  while(in.read_row(vendorId, pass_count, distance)){
    // std::cout << vendorId << std::endl;
    trips.insert_row(vendorId,pass_count,distance);
  }
  auto end = std::chrono::steady_clock::now();
  
  auto avg = Avg<"distance", double>(trips);
  if(avg.has_value()){
     std::cout << "avg distance is " << avg.value() << std::endl;
    };
}
