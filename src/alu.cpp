#include "alu.hpp"

void alu::update_set() {
      SET.write( S0.read() );
}
