#include <iostream>
#include "../../lib/aggregation/sum.hpp"
#include "../../lib/aggregation/min_max.hpp"
#include "../../third_party/fast-cpp-csv-parser/csv.h"
#include <chrono>
#include <cassert>
int main(void){
  std::cout << "Summing things" << std::endl;
  Table<Column<"id", int>, Column<"name", std::string> > users;
  users.insert_row(1,"Kirill");
  users.insert_row(2,"Zenia");
  int res = Sum<"id", int>(users);
  assert(res == 3);
  assert((Min<"id", int>(users) == 1));
  assert((Max<"id", int>(users) == 2));
  decltype(users) empty;
  assert((!Min<"id", int>(empty)));
  assert((!Max<"id", int>(empty)));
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
  auto load_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
  start = std::chrono::steady_clock::now();
  double distances_sum = Sum<"distance", double>(trips);
  end = std::chrono::steady_clock::now();
  auto sum_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

  std::cout << "Load took " << load_duration << ", sum took " << sum_duration << " in millis, result is [" << distances_sum << "] " << std::endl;
  start = std::chrono::steady_clock::now();
  auto min_max = Min<"distance", double>(trips);
  end = std::chrono::steady_clock::now();
  auto min_max_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
  std::cout << "Min took " << min_max_duration << ", result is [";
  if (min_max) std::cout << *min_max;
  else std::cout << "empty";
  std::cout << "]" << std::endl;


  start = std::chrono::steady_clock::now();
  min_max = Max<"distance", double>(trips);
  end = std::chrono::steady_clock::now();
  min_max_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
  std::cout << "Max took " << min_max_duration << ", result is [";
  if (min_max) std::cout << *min_max;
  else std::cout << "empty";
  std::cout << "]" << std::endl;

}
