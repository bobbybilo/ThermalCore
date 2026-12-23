#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

class ThermalGrid {
    std::size_t n_;
    double ambient_, rx_, ry_;
    std::vector<double> temperature_, heating_;
public:
    // rx = alpha*dt/dx^2, ry = alpha*dt/dy^2. For explicit 2D diffusion:
    // rx + ry <= 0.5 guarantees nonnegative update weights.
    ThermalGrid(std::size_t n, double ambient, double rx, double ry)
        : n_(n), ambient_(ambient), rx_(rx), ry_(ry) {
        if (n < 3 || n > 1000 || !std::isfinite(ambient) ||
            !std::isfinite(rx) || !std::isfinite(ry) ||
            rx < 0 || ry < 0 || rx + ry > 0.5)
            throw std::invalid_argument("invalid grid or unstable time step");
        temperature_.assign(n*n, ambient);
        heating_.assign(n*n, 0);
    }
    std::size_t size() const { return n_; }
    double at(std::size_t r, std::size_t c) const {
        if (r >= n_ || c >= n_) throw std::out_of_range("grid index");
        return temperature_[r*n_+c];
    }
    void set_source(std::size_t r, std::size_t c, double rise_per_step) {
        if (r == 0 || c == 0 || r >= n_-1 || c >= n_-1 ||
            !std::isfinite(rise_per_step) || rise_per_step < 0)
            throw std::invalid_argument("source must be finite and interior");
        heating_[r*n_+c] = rise_per_step;
    }
    void set_temperature(std::size_t r, std::size_t c, double value) {
        if (r == 0 || c == 0 || r >= n_-1 || c >= n_-1 || !std::isfinite(value))
            throw std::invalid_argument("temperature must be finite and interior");
        temperature_[r*n_+c] = value;
    }
    void step() {
        std::vector<double> next(n_*n_, ambient_);
        for (std::size_t r = 1; r < n_-1; ++r)
            for (std::size_t c = 1; c < n_-1; ++c) {
                auto k = r*n_+c;
                auto t = temperature_[k];
                next[k] = (1-2*rx_-2*ry_)*t
                        + rx_*(temperature_[k-1]+temperature_[k+1])
                        + ry_*(temperature_[k-n_]+temperature_[k+n_])
                        + heating_[k];
            }
        temperature_.swap(next);
    }
    double peak() const { return *std::max_element(temperature_.begin(),temperature_.end()); }
};
