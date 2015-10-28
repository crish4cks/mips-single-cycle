#ifndef AND_GATE_HPP
#define AND_GATE_HPP

#include <systemc.h>

template <unsigned n>
SC_MODULE(and_gate) {
    sc_in < sc_lv < n > > A;
    sc_out < sc_logic > Y;
  
    void and_generic() {
        Y.write( A.read().and_reduce() );
    }
  
    SC_CTOR(and_gate) {
        SC_METHOD(and_generic);
        sensitive << A;
    }
};
#endif

