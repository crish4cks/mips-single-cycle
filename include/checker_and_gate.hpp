#ifndef CHECKER_AND_GATE_HPP
#define CHECKER_AND_GATE_HPP

#include <iostream>
#include <iomanip>
#include "systemc.h"

using namespace std;

SC_MODULE(checker_and_gate) {
    
    sc_in<sc_logic> A[3];
    sc_in<sc_logic> Y;
    sc_in<bool> CLK;
    
    void check() {
      
        cout << setw(7) << "Time";  
	cout << setw(5) << "A";
	cout << setw(7) << "Y" << endl;
        
	while(true) {
	    wait(); // wait one clock cycle
	    cout << setw(7) << sc_time_stamp();
	    cout << setw(5);
	    for(unsigned i = 2; i >= 0; i--)
	        cout << A[i].read();
	    //cout << setw(5) << A[2].read() << A[1].read() << A[0].read();
	    cout << setw(5) << Y.read() << endl;
        }
    }
    
    SC_CTOR(checker_and_gate) {
        SC_THREAD(check);
	sensitive << CLK.pos();
	dont_initialize();
    }
    
  
};

#endif
