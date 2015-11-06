cmake_minimum_required (VERSION 2.6)

include_directories ("include")

add_library(full_adder "src/full_adder.cpp")

add_executable(test_and_gate "test/test_and_gate.cpp")
add_executable(test_or_gate "test/test_or_gate.cpp")
add_executable(test_xor_gate "test/test_xor_gate.cpp")
add_executable(test_full_adder "test/test_full_adder.cpp")

target_link_libraries(test_and_gate systemc)
target_link_libraries(test_or_gate systemc)
target_link_libraries(test_xor_gate systemc)
target_link_libraries(test_full_adder full_adder systemc)

enable_testing()


# Tests for and_gate  
add_test(and_gate[1] test_and_gate 000)
add_test(and_gate[2] test_and_gate 001)
add_test(and_gate[3] test_and_gate 010)
add_test(and_gate[4] test_and_gate 011)
add_test(and_gate[5] test_and_gate 100)
add_test(and_gate[6] test_and_gate 101)
add_test(and_gate[7] test_and_gate 110)
add_test(and_gate[8] test_and_gate 111)

# Tests for or_gate  
add_test(or_gate[1] test_or_gate 000)
add_test(or_gate[2] test_or_gate 001)
add_test(or_gate[3] test_or_gate 010)
add_test(or_gate[4] test_or_gate 011)
add_test(or_gate[5] test_or_gate 100)
add_test(or_gate[6] test_or_gate 101)
add_test(or_gate[7] test_or_gate 110)
add_test(or_gate[8] test_or_gate 111)

# Tests for xor_gate  
add_test(xor_gate[1] test_xor_gate 000)
add_test(xor_gate[2] test_xor_gate 001)
add_test(xor_gate[3] test_xor_gate 010)
add_test(xor_gate[4] test_xor_gate 011)
add_test(xor_gate[5] test_xor_gate 100)
add_test(xor_gate[6] test_xor_gate 101)
add_test(xor_gate[7] test_xor_gate 110)
add_test(xor_gate[8] test_xor_gate 111)

# Tests for full_adder
add_test(full_adder[1] test_full_adder 0 0 0)
add_test(full_adder[2] test_full_adder 0 0 1)
add_test(full_adder[3] test_full_adder 0 1 0)
add_test(full_adder[4] test_full_adder 0 1 1)
add_test(full_adder[5] test_full_adder 1 0 0)
add_test(full_adder[6] test_full_adder 1 0 1)
add_test(full_adder[7] test_full_adder 1 1 0)
add_test(full_adder[8] test_full_adder 1 1 1)
