cmake_minimum_required (VERSION 2.6)

include_directories ("include/components")
include_directories ("include/stimuli")
include_directories ("include/checkers")

add_library(full_adder "src/full_adder.cpp")
add_library(alu "src/alu.cpp")
add_library(alu32 "src/alu32.cpp")
add_library(alu_control "src/alu_control.cpp")
add_library(control "src/control.cpp")
add_library(datapath "src/datapath.cpp")
add_library(mips "src/mips.cpp")

add_executable(tb_not_gate "test/testbenches/tb_not_gate.cpp")
add_executable(tb_and_gate "test/testbenches/tb_and_gate.cpp")
add_executable(tb_or_gate "test/testbenches/tb_or_gate.cpp")
add_executable(tb_xor_gate "test/testbenches/tb_xor_gate.cpp")
add_executable(tb_full_adder "test/testbenches/tb_full_adder.cpp")
add_executable(tb_reg "test/testbenches/tb_reg.cpp")
add_executable(tb_shifter "test/testbenches/tb_shifter.cpp")
add_executable(tb_sign_extender "test/testbenches/tb_sign_extender.cpp")
add_executable(tb_decoder "test/testbenches/tb_decoder.cpp")
add_executable(tb_mux "test/testbenches/tb_mux.cpp")
add_executable(tb_alu "test/testbenches/tb_alu.cpp")
add_executable(tb_alu32 "test/testbenches/tb_alu32.cpp")
add_executable(tb_alu_control "test/testbenches/tb_alu_control.cpp")
add_executable(tb_control "test/testbenches/tb_control.cpp")
add_executable(tb_data_memory "test/testbenches/tb_data_memory.cpp")
add_executable(tb_instruction_memory "test/testbenches/tb_instruction_memory.cpp")
add_executable(tb_register_file "test/testbenches/tb_register_file.cpp")
add_executable(tb_mips "test/testbenches/tb_mips.cpp")

target_link_libraries(tb_not_gate systemc)
target_link_libraries(tb_and_gate systemc)
target_link_libraries(tb_or_gate systemc)
target_link_libraries(tb_xor_gate systemc)
target_link_libraries(tb_full_adder full_adder systemc)
target_link_libraries(tb_reg systemc)
target_link_libraries(tb_shifter systemc)
target_link_libraries(tb_sign_extender systemc)
target_link_libraries(tb_decoder systemc)
target_link_libraries(tb_mux systemc)
target_link_libraries(tb_alu alu full_adder systemc)
target_link_libraries(tb_alu32 alu32 alu full_adder systemc)
target_link_libraries(tb_alu_control alu_control systemc)
target_link_libraries(tb_control control systemc)
target_link_libraries(tb_data_memory systemc)
target_link_libraries(tb_instruction_memory systemc)
target_link_libraries(tb_register_file systemc)
target_link_libraries(tb_mips mips datapath control alu_control alu32 alu full_adder systemc)

enable_testing()

# Tests for not_gate  
add_test(not_gate[1] tb_not_gate 1)
add_test(not_gate[2] tb_not_gate 0)

# Tests for and_gate  
add_test(and_gate[1] tb_and_gate 000)
add_test(and_gate[2] tb_and_gate 001)
add_test(and_gate[3] tb_and_gate 010)
add_test(and_gate[4] tb_and_gate 011)
add_test(and_gate[5] tb_and_gate 100)
add_test(and_gate[6] tb_and_gate 101)
add_test(and_gate[7] tb_and_gate 110)
add_test(and_gate[8] tb_and_gate 111)

# Tests for or_gate  
add_test(or_gate[1] tb_or_gate 000)
add_test(or_gate[2] tb_or_gate 001)
add_test(or_gate[3] tb_or_gate 010)
add_test(or_gate[4] tb_or_gate 011)
add_test(or_gate[5] tb_or_gate 100)
add_test(or_gate[6] tb_or_gate 101)
add_test(or_gate[7] tb_or_gate 110)
add_test(or_gate[8] tb_or_gate 111)

# Tests for xor_gate  
add_test(xor_gate[1] tb_xor_gate 000)
add_test(xor_gate[2] tb_xor_gate 001)
add_test(xor_gate[3] tb_xor_gate 010)
add_test(xor_gate[4] tb_xor_gate 011)
add_test(xor_gate[5] tb_xor_gate 100)
add_test(xor_gate[6] tb_xor_gate 101)
add_test(xor_gate[7] tb_xor_gate 110)
add_test(xor_gate[8] tb_xor_gate 111)

# Tests for full_adder
add_test(full_adder[1] tb_full_adder 0 0 0)
add_test(full_adder[2] tb_full_adder 0 0 1)
add_test(full_adder[3] tb_full_adder 0 1 0)
add_test(full_adder[4] tb_full_adder 0 1 1)
add_test(full_adder[5] tb_full_adder 1 0 0)
add_test(full_adder[6] tb_full_adder 1 0 1)
add_test(full_adder[7] tb_full_adder 1 1 0)
add_test(full_adder[8] tb_full_adder 1 1 1)

# Tests for reg  
add_test(reg[1] tb_reg 00000000000000000000000000010000 1 1)
add_test(reg[2] tb_reg 00000000000000000000000010101010 1 1)
add_test(reg[3] tb_reg 00000000000000000000000010101011 1 1)
add_test(reg[4] tb_reg 00000000000000000000000010101010 0 0)
add_test(reg[5] tb_reg 00000000000000000000000010101010 0 1)

# Tests for shifter  
add_test(shifter[1] tb_shifter 00000000000000000000000000001010 0)
add_test(shifter[2] tb_shifter 00000000000000000000000000001010 1)
add_test(shifter[3] tb_shifter 10000000000000000000000000101011 0)
add_test(shifter[4] tb_shifter 00000000000000000001000000101011 1)

# Tests for sign_extender
add_test(sign_extender[1] tb_sign_extender 0000000000000010)
add_test(sign_extender[2] tb_sign_extender 0000000000000101)
add_test(sign_extender[3] tb_sign_extender 1000000000000001)

# Tests for decoder  
add_test(decoder[1] tb_decoder 00011)
add_test(decoder[2] tb_decoder 01010)
add_test(decoder[3] tb_decoder 11111)

# Tests for mux
add_test(mux[1] tb_mux 00000000000000000000000000001010000000000000000000000000000010110000000000000000000000000000110000000000000000000000000000001111 01)
add_test(mux[2] tb_mux 00000000000000000000000000001010000000000000000000000000000010110000000000000000000000000000110000000000000000000000000000001111 00)
add_test(mux[3] tb_mux 00000000000000000000000000001010000000000000000000000000000010110000000000000000000000000000110000000000000000000000000000001111 11)
add_test(mux[4] tb_mux 00000000000000000000000000001000000000000000000000000000000010110000000000000000000000000000110000000000000000000000000000001111 11)
add_test(mux[5] tb_mux 00000000000000000000000000001001000000000000000000000000000010110000000000000000000000000000110000000000000000000000000000001111 11)
add_test(mux[6] tb_mux 00000000000000000000000000001000000000000000000000000000000001110000000000000000000000000000110000000000000000000000000000001111 10)

# Tests for alu
add_test(alu[1] tb_alu 0 1 0 0 0 0 10)
add_test(alu[2] tb_alu 1 1 1 0 0 1 10)
add_test(alu[3] tb_alu 1 0 0 0 0 0 01)
add_test(alu[4] tb_alu 1 0 0 0 0 0 00)
add_test(alu[5] tb_alu 1 1 0 0 0 0 11)
add_test(alu[6] tb_alu 0 1 1 0 0 1 10)
add_test(alu[7] tb_alu 0 1 1 1 0 1 11)

# Tests for alu32
add_test(alu32[1] tb_alu32 00000000000000000000000000001010 00000000000000000000000000000011 0 0 10)
add_test(alu32[2] tb_alu32 01111111111111111111111111111111 01111111111111111111111111111111 0 0 10)
add_test(alu32[3] tb_alu32 00000000000000000000000000001010 00000000000000000000000000000011 0 1 10)
add_test(alu32[4] tb_alu32 00000000000000000000000000001010 00000000000000000000000000001011 0 1 10)
add_test(alu32[5] tb_alu32 00000000000000000000000000001010 00000000000000000000000000000011 0 1 11)
add_test(alu32[6] tb_alu32 00000000000000000000000000001010 00000000000000000000000000001011 0 1 11)
add_test(alu32[7] tb_alu32 00010000000001000000000000001010 00010000100000000000000000001011 0 0 00)
add_test(alu32[8] tb_alu32 00000000000000000000000000001010 00000000000000000000000000001011 0 0 01)
add_test(alu32[9] tb_alu32 00000000000000000000000000001010 00000000000000000000000000001011 1 1 00)

# Tests for alu_control
add_test(alu_control[1] tb_alu_control 01 110000)
add_test(alu_control[2] tb_alu_control 10 100010)
add_test(alu_control[3] tb_alu_control 10 101010)

# Tests for control
add_test(control[1] tb_control 000000)
add_test(control[2] tb_control 100011)
add_test(control[3] tb_control 101011)
add_test(control[4] tb_control 000100)
add_test(control[5] tb_control 111111)

# Tests for data_memory
add_test(data_memory[1] tb_data_memory 1 0 1 00000000000000000000000000000000 00000000000000000000000010111010)
add_test(data_memory[2] tb_data_memory 0 1 0 00000000000000000000000000000000 00000000000000000000000110111010)

# Tests for instruction_memory
add_test(instruction_memory[1] tb_instruction_memory 00000000000000000000000000000000)
add_test(instruction_memory[2] tb_instruction_memory 00000000000000000000000000000100)
add_test(instruction_memory[3] tb_instruction_memory 00000000000000000000000000001000)
add_test(instruction_memory[4] tb_instruction_memory 00000000000000000000000000001100)

# Tests for register_file
add_test(register_file[1] tb_register_file 0 1 00001 00010 00101 00000000000000000000000000001010)
