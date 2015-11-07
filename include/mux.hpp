#ifndef MUX_HPP
#define MUX_HPP

#include <systemc.h>
#include <cassert>
#include <cmath>

template <unsigned n_sel = 1, unsigned data_sz = 32, unsigned input_sz = 64>
SC_MODULE(mux) {
  
    sc_in <sc_lv<input_sz> > A;
    sc_in <sc_lv<n_sel> > SEL;
    sc_out <sc_lv<data_sz> > Y;
  
    void select_data() {
        Y.write( A.read().range(data_sz * (SEL.read().to_uint() + 1) - 1, data_sz * SEL.read().to_uint()) );
    }
  
    SC_CTOR(mux) {
        //input_size = data_sz * static_cast<unsigned>(pow(2, n_sel));
        assert(data_sz * static_cast<unsigned>(pow(2, n_sel)) == input_sz);
        SC_METHOD(select_data);
        sensitive << A << SEL;
    }
};

#endif