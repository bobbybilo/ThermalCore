#include "thermal.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    try {
        if (argc > 3) throw std::invalid_argument("usage: demo [steps] [grid.csv]");
        int steps = argc > 1 ? std::stoi(argv[1]) : 100;
        if (steps < 0 || steps > 100000) throw std::invalid_argument("steps must be 0..100000");
        ThermalGrid grid(21, 25, 0.2, 0.2);
        grid.set_temperature(10,10,100);
        grid.set_source(10,10,0.5);
        std::cout << "step,peak_c,center_c\n";
        std::cout << "0," << grid.peak() << ',' << grid.at(10,10) << '\n';
        for (int step = 1; step <= steps; ++step) {
            grid.step();
            if (step % 10 == 0 || step == steps)
                std::cout << step << ',' << grid.peak() << ',' << grid.at(10,10) << '\n';
        }
        if (argc > 2) {
            std::ofstream out(argv[2]);
            if (!out) throw std::runtime_error("cannot write grid");
            out << "row,column,temperature_c\n" << std::setprecision(12);
            for (std::size_t r=0;r<grid.size();++r)
                for (std::size_t c=0;c<grid.size();++c)
                    out << r << ',' << c << ',' << grid.at(r,c) << '\n';
            if (!out) throw std::runtime_error("grid output failed");
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
