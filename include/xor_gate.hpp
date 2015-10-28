#ifndef XOR_GATE_HPP
#define XOR_GATE_HPP

#include <systemc.h>

template <unsigned n>
SC_MODULE(xor_gate) {
    sc_in < sc_lv < n > > A;
    sc_out < sc_logic > Y;
  
    void xor_generic() {
        Y.write( A.read().xor_reduce() );
    }
  
    SC_CTOR(xor_gate) {
        SC_METHOD(xor_generic);
        sensitive << A;
    }
};
#endif

