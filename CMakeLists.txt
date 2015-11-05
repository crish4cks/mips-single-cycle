cmake_minimum_required (VERSION 2.6)

include_directories ("include")

add_library(full_adder "src/full_adder.cpp")

add_executable(test_or_gate "test/test_or_gate.cpp")
add_executable(test_full_adder "test/test_full_adder.cpp")

target_link_libraries(test_or_gate systemc)
target_link_libraries(test_full_adder full_adder systemc)

enable_testing()

# Full adder tests
add_test(Test[1] test_full_adder 0 0 0)
add_test(Test[2] test_full_adder 0 0 1)
add_test(Test[3] test_full_adder 0 1 0)
add_test(Test[4] test_full_adder 0 1 1)
add_test(Test[5] test_full_adder 1 0 0)
add_test(Test[6] test_full_adder 1 0 1)
add_test(Test[7] test_full_adder 1 1 0)
add_test(Test[8] test_full_adder 1 1 1)
