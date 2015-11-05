#include <systemc.h>
#include <cassert>
#include "and_gate.hpp"
#include "stimulus_and_gate.hpp"
#include "checker_and_gate.hpp"

int sc_main(int argc, char* argv[]) {
    
    // Stimulus signals
    sc_signal< sc_lv<3> > Asig;
    sc_signal<sc_logic> Ysig;
    sc_clock TestCLK("TestClock", 100, SC_NS, 0.5, 0, SC_NS);
    
    // Instatiate the stimulus generator
    stimulus_and_gate stim("StimGen");
    
    // Assign signals
    stim.CLK(TestCLK);
    stim.A(Asig);
    
    
    // Instantiate the Device Under Test (default constructor)
    and_gate<3> DUT("AndGate");           
                   
    // Assign signals
    DUT.A(Asig);                             
    DUT.Y(Ysig);
    
    
    // Instatiate the checker
    checker_and_gate chk("Checker");
    
    // Assign signals
    chk.CLK(TestCLK);
    chk.A(Asig);                             
    chk.Y(Ysig);
    
    
    // Check the number of arguments passed
    if(argc != 2) {
      
        // Only for graphic simulation
        sc_trace_file *fp;          
    
        // Create (and open in write mode) a .vcd file
        fp = sc_create_vcd_trace_file("and_gate");  
    
        // Set tracing resolution
        fp->set_time_unit(1, SC_NS);          
    
        // Add signals to trace file
	sc_trace(fp, TestCLK, "CLK");
        sc_trace(fp, Asig, "A");                  
        sc_trace(fp, Ysig, "Y");
        
        // Run simulation	
        sc_start();
	//sc_start(100, SC_NS); 
    
        // Close the .vcd file
        sc_close_vcd_trace_file(fp);
    
        // Launch gtkwave to see the output waveforms (you need to have it installed on your OS)
        //system("gtkwave wave.vcd");        

    }  
    else {
      
        // Take the inputs from command line
        //Asig = sc_lv<3>(argv[1][0]);
        Asig = argv[1][0];
	
	
	// Perform tests
        if(Asig.read() == "000")
            assert(Ysig == '0');
        cout << " AND first: " << Asig.read() << endl;

	if(Asig.read() == "001")
            assert(Ysig == '0');
	
	if(Asig.read() == "010")
            assert(Ysig == '0');
	
	if(Asig.read() == "011")
            assert(Ysig == '0');
	
	if(Asig.read() == "100")
            assert(Ysig == '0');
	
	if(Asig.read() == "101")
            assert(Ysig == '0');
          
        if(Asig.read() == "110")
            assert(Ysig == '0');
	
	if(Asig.read() == "111")
            assert(Ysig == '1');
	
    }           

    return 0;
    
}

