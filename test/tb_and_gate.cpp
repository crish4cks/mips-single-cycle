#include <string>
#include "and_gate.hpp"
#include "stimulus_and_gate.hpp"
#include "checker_and_gate.hpp"

using namespace std;

int sc_main(int argc, char* argv[]) {
  
    string str("");
    char ch[2];
    
    // Stimulus signals
    sc_signal<sc_logic> Asig[3];
    sc_signal<sc_logic> Ysig;
    sc_clock TestCLK("TestClock", 100, SC_NS, 0.5, 0, SC_NS);
    
    
    // Instantiate the Device Under Test (default constructor)
    and_gate<3> DUT("AndGate");           
                   
    // Assign signals
    for(unsigned i = 0; i < 3; i++)
        DUT.A[i](Asig[i]);                             
    DUT.Y(Ysig);
    
    
    // Check the number of arguments passed
    if(argc != 2) {
      
        // Instatiate the stimulus generator
        stimulus_and_gate stim("StimGen");
    
        // Assign signals
        stim.CLK(TestCLK);
	for(unsigned i = 0; i < 3; i++)
            stim.A[i](Asig[i]);
      
	// Instatiate the checker
        checker_and_gate chk("Checker");
    
        // Assign signals
        chk.CLK(TestCLK);
	for(unsigned i = 0; i < 3; i++)
            chk.A[i](Asig[i]);                             
        chk.Y(Ysig);
    
	
        // Only for graphic simulation
        sc_trace_file *fp;          
    
        // Create (and open in write mode) a .vcd file
        fp = sc_create_vcd_trace_file("and_gate");  
    
        // Set tracing resolution
        fp->set_time_unit(1, SC_NS);          
    
        // Add signals to trace file
	sc_trace(fp, TestCLK, "CLK");
	/*for(unsigned i = 2; i >= 0; i--) {
            sprintf(ch, "%d", i);
	    sc_trace(fp, Asig[i], "A[" + string(ch) + "]");
	}*/
        //sc_trace(fp, Ysig, "Y");
        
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
        for(unsigned i = 0; i < 3; i++)
            Asig[i].write(sc_logic(argv[1][i]));
	
	
	// Perform tests with cmake
	
	sc_start(1, SC_NS);
	
        if((str = argv[1]) == "000")
            return !(Ysig.read() == '0');

	if((str = argv[1]) == "001")
            return !(Ysig.read() == '0');
	
	if((str = argv[1]) == "010")
            return !(Ysig.read() == '0');
	
	if((str = argv[1]) == "011")
            return !(Ysig.read() == '0');
	
	if((str = argv[1]) == "100")
            return! (Ysig.read() == '0');
	
	if((str = argv[1]) == "101")
            return !(Ysig.read() == '0');
          
        if((str = argv[1]) == "110")
            return !(Ysig.read() == '0');
	
	if((str = argv[1]) == "111")
            return !(Ysig.read() == '1');
	
    }           

    return 0;
    
}

