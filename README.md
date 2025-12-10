# Simple Aircraft Pitch & Altitude Simulator (C++)

This is a small C++17 console application that simulates a very simplified 1D aircraft model:
forward speed, pitch attitude, vertical speed, and altitude.

The focus is on a **discrete-time simulation loop**, state updates, and user control inputs,
not on realistic aerodynamics.

## Features

- C++17 single-file implementation (`main.cpp`)
- `AircraftState` and `ControlInput` structs with an `AircraftSimulator` class
- Discrete time step update loop (default 0.1 s)
- User controls once per simulated second:
  - Throttle (0–100%)
  - Pitch command in degrees (nose up / nose down)
- Logs each simulation step to `flight_log.csv` for plotting altitude, pitch, and speed over time

## Build & Run (MSYS2 / MinGW-w64 on Windows)

```bash
g++ -std=c++17 -O2 -o aircraft_sim main.cpp
./aircraft_sim
