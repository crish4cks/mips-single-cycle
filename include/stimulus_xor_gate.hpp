#ifndef STIMULUS_XOR_GATE_HPP
#define STIMULUS_XOR_GATE_HPP

#include "systemc.h"

SC_MODULE(stimulus_xor_gate) {
    sc_out< sc_lv<3> > A;
    sc_in<bool> CLK;

    void StimulusGenerator() {
        
        A.write("000");
        wait();
      
        A.write("001");
        wait();
    
        A.write("010");
        wait();

        A.write("011");
        wait();

        A.write("100");
        wait();
	
	A.write("101");
        wait();
	
	A.write("110");
        wait();
	
	A.write("111");
        wait();
        
        sc_stop();
    }
  
    SC_CTOR(stimulus_xor_gate) {
        SC_THREAD(StimulusGenerator);
        sensitive << CLK.pos();
	dont_initialize();
    }
};

#endif
