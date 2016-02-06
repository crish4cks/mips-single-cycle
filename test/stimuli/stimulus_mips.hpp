#ifndef STIMULUS_MIPS_HPP
#define STIMULUS_MIPS_HPP

#include "systemc.h"
#include <fstream>
#include <string>

SC_MODULE(stimulus_mips) {
    sc_out<sc_logic> RST;
    sc_in<bool> CLK;

    void StimulusGenerator() {
        //wait(5, SC_NS);
        /*
        for(unsigned i = 0; i < getNumInstr(); i++) {
            RST.write(SC_LOGIC_1);
	    wait();
        }	
        sc_stop();
        */
	while(true) {
	    RST.write(SC_LOGIC_1);
	    wait();  
	}
    }
  
    SC_CTOR(stimulus_mips) {
	RST.initialize(SC_LOGIC_0);        
        SC_THREAD(StimulusGenerator);
        sensitive << CLK.pos();
	dont_initialize();
    }
    /*
    private:
      
        // counts the number of instructions by reading rom.txt
        unsigned getNumInstr() const {
            string mem_byte;
	    unsigned i = 0;
	    ifstream mem_file("../test/data/rom.txt");
	    if(mem_file.is_open()) {
	        while(getline(mem_file, mem_byte))
		    i++;
		mem_file.close();
	    }    
	    else cout << "Unable to open rom.txt in read mode!";
	    return i / 4;
        }        
    */
};

#endif