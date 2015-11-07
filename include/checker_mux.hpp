#ifndef CHECKER_MUX_HPP
#define CHECKER_MUX_HPP

#include <iostream>
#include <iomanip>
#include "systemc.h"

using namespace std;

SC_MODULE(checker_mux) {
    
    sc_in<sc_lv<128> > A;
    sc_in<sc_lv<32> > Y;
    sc_in<sc_lv<2> > SEL;
    sc_in<bool> CLK;
    
    void check() {
      
        cout << setw(7) << "Time"; 
	cout << setw(3) << "A";
	cout << setw(37) << "SEL";
	cout << setw(3) << "Y" << endl;
        
	while(true) {
	    wait(); // wait one clock cycle
	    cout << setw(7) << sc_time_stamp();  
	    cout << hex << setw(35) << A.read();
	    cout << hex << setw(3) << SEL.read();
	    cout << hex << setw(13) << Y.read() << endl;	    
        }
    }
    
    SC_CTOR(checker_mux) {
        SC_THREAD(check);
	sensitive << CLK.pos();
	dont_initialize();
    }
    
  
};

#endif
