#include <systemc.h>
#include <cassert>
#include "full_adder.hpp"

int sc_main(int argc, char* argv[]) {
    
    // stimulus signals
    sc_signal< sc_logic > A0, B0, CIN0, S0, COUT0;
    
    // check 
    if(argc != 4)
        return 1;
    else {
        A0 = sc_logic(argv[1][0]);
        B0 = sc_logic(argv[2][0]);
        CIN0 = sc_logic(argv[3][0]);
    }
     
    
    // instantiate the Device Under Test (default constructor)
    full_adder DUT("full_adder");           
                   
    // assign signals
    DUT.A(A0);                             
    DUT.B(B0);
    DUT.CIN(CIN0);
    DUT.S(S0);
    DUT.COUT(COUT0);

    
    /* Only for graphic simulation */
    sc_trace_file *fp;          
    
    // create (and open in write mode) a .vcd file
    fp = sc_create_vcd_trace_file("wave");  
    
    // set tracing resolution
    fp->set_time_unit(100, SC_PS);          
    
    // add signals to trace file
    sc_trace(fp, A0, "A");                  
    sc_trace(fp, B0, "B");
    sc_trace(fp, CIN0, "CIN");
    sc_trace(fp, S0, "S");
    sc_trace(fp, COUT0, "COUT");
    
    
    // run simulation
    sc_start(100, SC_NS); 

    
    // close the .vcd file
    sc_close_vcd_trace_file(fp);
    
    // launch gtkwave to see the output waveforms (you need to have it installed on your OS)
    //system("gtkwave wave.vcd");           

 
    /* Some tests */
    if(A0 == '0' && B0 == '0' && CIN0 == '0')
        assert(S0 == '0' && COUT0 == '0');

    if(A0 == '0' && B0 == '0' && CIN0 == '1')
        assert(S0 == '1' && COUT0 == '0');

    if(A0 == '0' && B0 == '1' && CIN0 == '0')
        assert(S0 == '1' && COUT0 == '0');

    if(A0 == '0' && B0 == '1' && CIN0 == '1')
        assert(S0 == '0' && COUT0 == '1');

    if(A0 == '1' && B0 == '0' && CIN0 == '0')
        assert(S0 == '1' && COUT0 == '0');

    if(A0 == '1' && B0 == '0' && CIN0 == '1')
        assert(S0 == '0' && COUT0 == '1');

    if(A0 == '1' && B0 == '1' && CIN0 == '0')
        assert(S0 == '0' && COUT0 == '1');

    if(A0 == '1' && B0 == '1' && CIN0 == '1')
        assert(S0 == '1' && COUT0 == '1');

}

