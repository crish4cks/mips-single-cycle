#ifndef CHECKER_FULL_ADDER
#define CHECKER_FULL_ADDER

#include <iostream>
#include <iomanip>
#include "systemc.h"

using namespace std;

SC_MODULE(checker_full_adder) {
    
    sc_in<sc_logic> A, B, CIN, Y, COUT;
    sc_in<bool> CLK;
    
    void check() {
      
        cout << setw(7) << "Time";  
	cout << setw(5) << "A";
	cout << setw(5) << "B";
	cout << setw(5) << "CIN";
	cout << setw(5) << "Y";
	cout << setw(5) << "COUT" << endl;
        
	while(true) {
	    cout << setw(7) << sc_time_stamp();  
	    cout << setw(5) << A.read();
	    cout << setw(5) << B.read();
	    cout << setw(5) << CIN.read();
	    cout << setw(5) << Y.read();
	    cout << setw(5) << COUT.read() << endl;
	    wait();
        }
    }
    
    SC_CTOR(checker_full_adder) {
        SC_THREAD(check);
	sensitive << CLK.pos();
    }
    
  
};

#endif
