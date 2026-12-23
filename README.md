# ThermalCore — 2D Heat Diffusion Simulator

An AI-assisted C++ educational model for studying heat spreading across a simplified semiconductor-like plate. The solver uses an explicit finite-difference update on a square mesh, with fixed ambient boundaries and optional localized heating.

## Model

For each interior cell, the new temperature is a weighted combination of its previous temperature, four neighbors and an optional temperature rise per step. Horizontal and vertical Fourier numbers are rx = alpha*dt/dx² and ry = alpha*dt/dy². The explicit scheme rejects rx + ry > 0.5 (unstable for this discretization). Boundaries remain at ambient temperature.

```mermaid
flowchart LR
  A[Initial field and source] --> B[Validate stability]
  B --> C[Five-point stencil]
  C --> D[Swap buffers]
  D --> C
  D --> E[Peak temperature and CSV]
```

## Run

```sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o demo
./demo 100 thermal.csv > peak.csv
g++ -std=c++17 -Wall -Wextra -pedantic tests.cpp -o tests
./tests
```

The default 21×21 grid starts at 25°C with a 100°C central hotspot and a synthetic 0.5°C-per-step central source. Inspect peak.csv for temporal behavior and thermal.csv for the final spatial field. Plot the final field as a heatmap in a spreadsheet or Python.

Six tests cover uniform equilibrium, the exact first impulse step, cooling, source behavior, instability rejection and boundary validation.

## Scope

This is a numerical experiment rather than a calibrated thermal model: source rise per step is not specified in watts, geometry and material properties are not measured, and the model omits convection, packaging and 3D heat transfer. It is not suitable for hardware qualification.

Next: map physical dimensions, thermal diffusivity and volumetric power to the discretization; compare numerical convergence against an analytical solution.
