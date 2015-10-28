#ifndef OR_GATE_HPP
#define OR_GATE_HPP

#include <systemc.h>

template <unsigned n>
SC_MODULE(or_gate) {
    sc_in < sc_lv < n > > A;
    sc_out < sc_logic > Y;
  
    void or_generic() {
        Y.write( A.read().or_reduce() );
    }
  
    SC_CTOR(or_gate) {
        SC_METHOD(or_generic);
        sensitive << A;
    }
};
#endif

