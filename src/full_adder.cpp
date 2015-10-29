#include "full_adder.hpp"

void full_adder::sum() {
      Y.write(A.read() ^ B.read() ^ CIN.read());
      COUT.write( ( ( A.read() ^ B.read() ) & CIN.read() ) | ( A.read() & B.read() ) ); 
}
