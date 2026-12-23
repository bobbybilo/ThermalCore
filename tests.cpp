#include "thermal.hpp"
#include <cassert>
#include <iostream>
int main() {
    ThermalGrid constant(5,25,.2,.2);
    for(int i=0;i<20;++i) constant.step();
    assert(std::abs(constant.peak()-25)<1e-10);
    ThermalGrid impulse(5,0,.2,.2);
    impulse.set_temperature(2,2,100); impulse.step();
    assert(std::abs(impulse.at(2,2)-20)<1e-10);
    assert(std::abs(impulse.at(1,2)-20)<1e-10);
    assert(impulse.at(1,1)==0);
    for(int i=0;i<100;++i) impulse.step();
    assert(impulse.peak()<0.01 && impulse.peak()>=0);
    ThermalGrid source(5,25,.2,.2);
    source.set_source(2,2,2); source.step();
    assert(std::abs(source.at(2,2)-27)<1e-10);
    assert(source.at(0,0)==25);
    try { ThermalGrid bad(5,25,.3,.3); assert(false); }
    catch(const std::invalid_argument&) {}
    try { source.set_source(0,0,1); assert(false); }
    catch(const std::invalid_argument&) {}
    std::cout << "6 thermal test scenarios passed\n";
}
