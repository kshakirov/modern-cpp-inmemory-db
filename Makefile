GCC=g++-16
FLAGS=-std=c++26  -O2 -pthread
#FLAGS=-std=c++26 -fmodules-ts

all:


	$(GCC) bin/main.C lib/lattice_storage/lattice_storage.C -o bin/main $(FLAGS)

coroutine:
	$(GCC) test/test_coroutince.   -o test/coroutince $(FLAGS)

test_template:
	$(GCC) test/test_templates.C   -o test/test_templates $(FLAGS)

test_cartesian:
	$(GCC) test/test_cartesian_product_2.C   -o test/test_cartesian_product_2 $(FLAGS)	

test_select_indices:
	$(GCC) test/test_select_indices.C -o test/test_select_indices $(FLAGS)
test_projection:
	$(GCC) test/test_projection.C -o test/test_projection $(FLAGS)

test_union:
	$(GCC) test/test_union.C -o test/test_union $(FLAGS)

test_difference:
	$(GCC) test/test_difference.C -o test/test_difference $(FLAGS)


test_count:
	$(GCC) test/aggregation/test_count.C -o test/aggregation/test_count $(FLAGS)

test_sum:
	$(GCC) test/aggregation/test_sum.C -o test/aggregation/test_sum $(FLAGS)

test_avg:
	$(GCC) test/aggregation/test_average.C -o test/aggregation/test_average $(FLAGS)

test_batch:
	$(GCC) test/batch/test_select.C -o test/batch/test_select $(FLAGS)



.PHONY: test

test: test_select_indices test_projection test_cartesian test_union test_difference
