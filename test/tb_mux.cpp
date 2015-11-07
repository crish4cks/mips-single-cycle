#include <systemc.h>
#include "mux.hpp"
#include "stimulus_mux.hpp"
#include "checker_mux.hpp"

int sc_main(int argc, char* argv[]) {
  
    // Suppress zero-time warnings related to numeric conversions
    sc_report_handler::set_actions(SC_ID_VECTOR_CONTAINS_LOGIC_VALUE_, SC_DO_NOTHING);
    
    // Stimulus signals
    sc_signal<sc_lv<128> > Asig;
    sc_signal<sc_lv<2> > SELsig;
    sc_signal<sc_lv<32> > Ysig;
    sc_clock TestCLK("TestClock", 100, SC_NS, 0.5, 0, SC_NS);
    
    
    // Instantiate the Device Under Test (default constructor)
    mux<2,32,128> DUT("Mux");           
                   
    // Assign signals
    DUT.A(Asig);         
    DUT.SEL(SELsig);
    DUT.Y(Ysig);
    
    
    // Check the number of arguments passed
    if(argc != 3) {
      
        // Instatiate the stimulus generator
        stimulus_mux stim("StimGen");
    
        // Assign signals
        stim.CLK(TestCLK);
        stim.A(Asig);
	stim.SEL(SELsig);
      
	// Instatiate the checker
        checker_mux chk("Checker");
    
        // Assign signals
        chk.CLK(TestCLK);
        chk.A(Asig);   
	chk.SEL(SELsig);
        chk.Y(Ysig);
    
	
        // Only for graphic simulation
        sc_trace_file *fp;          
    
        // Create (and open in write mode) a .vcd file
        fp = sc_create_vcd_trace_file("mux");  
    
        // Set tracing resolution
        fp->set_time_unit(1, SC_NS);          
    
        // Add signals to trace file
	sc_trace(fp, TestCLK, "CLK");
        sc_trace(fp, Asig, "A");                  
	sc_trace(fp, SELsig, "SEL");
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
        Asig.write(argv[1]);
	SELsig.write(argv[1]);
	
	
	// Perform tests with cmake
	
	sc_start(1, SC_NS);
	
        if(Asig.read() == "00000000000000000000000000001010000000000000000000000000000010110000000000000000000000000000110000000000000000000000000000001111" 
	   && SELsig.read() =="01")
            return !(Ysig.read() == "00000000000000000000000000001100");

	if(Asig.read() == "00000000000000000000000000001010000000000000000000000000000010110000000000000000000000000000110000000000000000000000000000001111" 
	   && SELsig.read() =="00")
            return !(Ysig.read() == "00000000000000000000000000001111");
	    
	if(Asig.read() == "00000000000000000000000000001010000000000000000000000000000010110000000000000000000000000000110000000000000000000000000000001111" 
	   && SELsig.read() =="11")
            return !(Ysig.read() == "00000000000000000000000000001010");
	    
	if(Asig.read() == "00000000000000000000000000001000000000000000000000000000000010110000000000000000000000000000110000000000000000000000000000001111" 
	   && SELsig.read() =="11")
            return !(Ysig.read() == "00000000000000000000000000001000");
	    
	if(Asig.read() == "00000000000000000000000000001001000000000000000000000000000010110000000000000000000000000000110000000000000000000000000000001111" 
	   && SELsig.read() =="11")
            return !(Ysig.read() == "00000000000000000000000000001001");
	    
	if(Asig.read() == "00000000000000000000000000001000000000000000000000000000000001110000000000000000000000000000110000000000000000000000000000001111" 
	   && SELsig.read() =="10")
            return !(Ysig.read() == "00000000000000000000000000000111");
	
    }           

    return 0;
    
}

