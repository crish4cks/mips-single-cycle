#ifndef CHECKER_MIPS_HPP
#define CHECKER_MIPS_HPP

#include <iostream>
#include <iomanip>
#include "systemc.h"

using namespace std;

SC_MODULE(checker_mips) {
    
    sc_in<bool> CLK;
    sc_in<sc_logic> RST; 
    sc_in<sc_logic> INSTRUCTION[32];
    sc_in<sc_logic> PROGRAM_COUNTER[32];
    sc_in<sc_logic> REGFILE_READ_REG_1[5]; 
    sc_in<sc_logic> REGFILE_READ_REG_2[5];
    sc_in<sc_logic> REGFILE_WRITE_REG[5];
    sc_in<sc_logic> REGFILE_WRITE_DATA[32];
    sc_in<sc_logic> REGFILE_READ_DATA_1[32];
    sc_in<sc_logic> REGFILE_READ_DATA_2[32];
    sc_in<sc_logic> MEM_DATA_ADDRESS[32];
    sc_in<sc_logic> MEM_READ_DATA[32];
    sc_in<sc_logic> MEM_WRITE_DATA[32];
    sc_in<sc_logic> ALUSRC;
    sc_in<sc_logic> MEMREAD; 
    sc_in<sc_logic> MEMWRITE;
    sc_in<sc_logic> MEMTOREG; 
    sc_in<sc_logic> REGDST; 
    sc_in<sc_logic> REGWRITE; 
    sc_in<sc_logic> BRANCH_SEL;
    sc_in<sc_logic> JUMP;
    sc_in<sc_logic> ALU_OPERATION[4];
    sc_in<sc_logic> Z, V;

    void check() {
 
        sc_lv<4> alu_operation;
        sc_lv<5> regfile_read_reg_1, regfile_read_reg_2, regfile_write_reg;
        sc_lv<32> instruction; 
        sc_lv<32> program_counter;
        sc_lv<32> mem_data_address;
        sc_lv<32> mem_read_data; 
        sc_lv<32> mem_write_data; 
        sc_lv<32> regfile_write_data; 
        sc_lv<32> regfile_read_data_1; 
        sc_lv<32> regfile_read_data_2;

        cout << setw(7) << "Time";  
        cout << setw(5) << "CLK";
        cout << setw(5) << "RST";
        cout << setw(10) << "INSTRUCTION";
        cout << setw(17) << "PROGRAM_COUNTER";
        cout << setw(17) << "REGFILE_READ_REG_1";
        cout << setw(17) << "REGFILE_READ_REG_2";
        cout << setw(16) << "REGFILE_WRITE_REG";
        cout << setw(12) << "REGFILE_WRITE_DATA";
        cout << setw(13) << "REGFILE_READ_DATA_1";
        cout << setw(13) << "REGFILE_READ_DATA_2";
        cout << setw(13) << "MEM_DATA_ADDRESS";
        cout << setw(13) << "MEM_READ_DATA";
        cout << setw(13) << "MEM_WRITE_DATA";
        cout << setw(13) << "ALUSRC";
        cout << setw(13) << "MEMREAD"; 
        cout << setw(13) << "MEMWRITE";
        cout << setw(13) << "MEMTOREG"; 
        cout << setw(13) << "REGDST"; 
        cout << setw(13) << "REGWRITE"; 
        cout << setw(13) << "BRANCH_SEL";
        cout << setw(13) << "JUMP";
        cout << setw(13) << "ALU_OPERATION";
        cout << setw(13) << 'Z';
        cout << setw(13) << 'V' << endl;

	while(true) {
	    wait(); // wait one clock cycle
	    
	    for(unsigned i = 0; i < 5; i++) {
	        regfile_read_reg_1[i] = REGFILE_READ_REG_1[i].read();
		regfile_read_reg_2[i] = REGFILE_READ_REG_2[i].read();
		regfile_write_reg[i] = REGFILE_WRITE_REG[i].read();
		if(i < 4)
		    alu_operation[i] = ALU_OPERATION[i].read();
	    }
	   
	    for(unsigned i = 0; i < 32; i++) {
	        instruction[i] = INSTRUCTION[i].read();
	        program_counter[i] = PROGRAM_COUNTER[i].read();
	        regfile_write_data[i] = REGFILE_WRITE_DATA[i].read();
                regfile_read_data_1[i] = REGFILE_READ_DATA_1[i].read();
                regfile_read_data_2[i] = REGFILE_READ_DATA_2[i].read();
                mem_data_address[i] = MEM_DATA_ADDRESS[i].read();
                mem_read_data[i] = MEM_READ_DATA[i].read();
                mem_write_data[i] = MEM_WRITE_DATA[i].read();
	    }
	    
	    cout << setw(7) << sc_time_stamp();
            cout << setw(3) << CLK.read();
            cout << setw(5) << RST.read();
	    
	    cout << setw(12) << instruction.to_string(SC_HEX_US, false);
	    cout << setw(12) << program_counter.to_string(SC_HEX_US, false);
	    cout << setw(11) << regfile_read_reg_1.to_string(SC_HEX_US, false);
	    cout << setw(17) << regfile_read_reg_2.to_string(SC_HEX_US, false);
	    cout << setw(17) << regfile_write_reg.to_string(SC_HEX_US, false);
	    cout << setw(22) << regfile_write_data.to_string(SC_HEX_US, false);
	    cout << setw(12) << regfile_read_data_1.to_string(SC_HEX_US, false);
	    cout << setw(13) << regfile_read_data_2.to_string(SC_HEX_US, false);
	    cout << setw(12) << mem_data_address.to_string(SC_HEX_US, false);
	    cout << setw(12) << mem_read_data.to_string(SC_HEX_US, false);
	    cout << setw(12) << mem_write_data.to_string(SC_HEX_US, false);
	    
	    cout << setw(5) << ALUSRC.read();
	    cout << setw(5) << MEMREAD.read();
	    cout << setw(5) << MEMWRITE.read();
	    cout << setw(5) << MEMTOREG.read();
	    cout << setw(5) << REGDST.read();
	    cout << setw(5) << REGWRITE.read();
	    cout << setw(5) << BRANCH_SEL.read();
	    cout << setw(5) << JUMP.read();
	    cout << setw(12) << alu_operation.to_string(SC_HEX_US, false);
	    cout << setw(5) << Z.read();
	    cout << setw(5) << V.read();
        }
    }

    SC_CTOR(checker_mips) {
        SC_THREAD(check);
	sensitive << CLK.pos();
	dont_initialize();
    }

};

#endif