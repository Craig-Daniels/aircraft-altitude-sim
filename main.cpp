#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <algorithm> // std::clamp
#include <string>
#include <sstream>


constexpr double kPi = 3.14159265358979323846;


struct AircraftState {
    double timeSeconds   = 0.0;
    double altitudeFeet  = 5000.0; // start at 5,000 ft
    double speedKnots    = 200.0;  // forward airspeed
    double pitchDeg      = 0.0;    // nose attitude
    double verticalFps   = 0.0;    // vertical speed (ft/s)
};

struct ControlInput {
    double throttlePercent = 50.0; // 0–100
    double pitchCommandDeg = 0.0;  // commanded pitch angle
};

class AircraftSimulator {
public:
    AircraftSimulator(double dtSeconds)
        : dt(dtSeconds) {}

    void step(AircraftState& state, const ControlInput& input) {
        // Very simple "physics" – not realistic, just plausible.

        // Smoothly drive pitch towards commanded pitch
        double pitchError = input.pitchCommandDeg - state.pitchDeg;
        double pitchRate  = std::clamp(pitchError * 0.5, -5.0, 5.0); // deg/s
        state.pitchDeg += pitchRate * dt;

        // Convert pitch to radians for trig
        double pitchRad = state.pitchDeg * kPi / 180.0;

        // Speed changes with throttle (tiny toy model)
        // Assume "cruise" at 50% throttle ≈ 200 knots
        double targetSpeed = 100.0 + input.throttlePercent * 2.0; // range ~100–300 kt
        double speedError  = targetSpeed - state.speedKnots;
        double accel       = std::clamp(speedError * 0.1, -5.0, 5.0); // kt/s
        state.speedKnots += accel * dt;

        // Convert speed from knots to ft/s
        double speedFps = state.speedKnots * 1.68781;

        // Vertical speed = forward speed * sin(pitch)
        state.verticalFps = speedFps * std::sin(pitchRad);

        // Integrate altitude
        state.altitudeFeet += state.verticalFps * dt;

        // Time
        state.timeSeconds += dt;
    }

private:
    double dt; // time step (seconds)
};

void printState(const AircraftState& s, const ControlInput& u) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "t=" << std::setw(6) << s.timeSeconds << " s  |  "
              << "Alt=" << std::setw(8) << s.altitudeFeet << " ft  |  "
              << "Spd=" << std::setw(6) << s.speedKnots << " kt  |  "
              << "Pitch=" << std::setw(6) << s.pitchDeg << " deg  |  "
              << "VS=" << std::setw(7) << s.verticalFps << " ft/s  |  "
              << "Thr=" << std::setw(5) << u.throttlePercent << " %\n";
}

bool readDouble(const std::string& prompt, double& out) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            // EOF or serious input error
            return false;
        }

        // Trim whitespace (optional, but nice)
        while (!line.empty() && (line.back() == ' ' || line.back() == '\t')) {
            line.pop_back();
        }

        if (line.empty()) {
            std::cout << "Please enter a number.\n";
            continue;
        }

        std::stringstream ss(line);
        if (ss >> out) {
            return true; // got a valid number
        }

        std::cout << "Please enter a valid number.\n";
    }
}


int main() {
    const double dt = 0.1;          // time step (seconds)
    const double simDuration = 60;  // total sim time in seconds

    AircraftState state;
    ControlInput control;

    AircraftSimulator sim(dt);

    std::cout << "=== Simple Aircraft Pitch & Altitude Simulator ===\n";
    std::cout << "Time step: " << dt << " s, duration: " << simDuration << " s\n";
    std::cout << "You will enter control inputs every 1.0 second of sim time.\n";
    std::cout << "Throttle: 0-100 (%), Pitch cmd: -10 to +20 deg (approx)\n\n";

    // Open CSV log file
    std::ofstream log("flight_log.csv");
    if (!log) {
        std::cerr << "Failed to open flight_log.csv for writing.\n";
        return 1;
    }

    log << "time_s,altitude_ft,speed_kt,pitch_deg,vertical_fps,throttle_pct,pitch_cmd_deg\n";

    double nextInputTime = 0.0;
    bool quit = false;

    while (state.timeSeconds <= simDuration && !quit) {
        // At each whole second, ask the user for new control inputs
        if (state.timeSeconds >= nextInputTime - 1e-6) {
        std::cout << "\n--- Time " << state.timeSeconds << " s ---\n";
        printState(state, control);

        double thr;
        if (!readDouble("Enter throttle (0-100, or -1 to quit): ", thr)) {
            std::cerr << "Input stream closed. Exiting.\n";
            break;
        }

        if (thr < 0.0) {
            std::cout << "Quit requested.\n";
            quit = true;
        } else {
            control.throttlePercent = std::clamp(thr, 0.0, 100.0);
        }

        if (!quit) {
            double pcmd;
            if (!readDouble("Enter pitch command in degrees (-15 to +25): ", pcmd)) {
                std::cerr << "Input stream closed. Exiting.\n";
                break;
            }
            control.pitchCommandDeg = std::clamp(pcmd, -15.0, 25.0);
        }

        nextInputTime += 1.0;
    }



        // Log pre-step state
        log << std::fixed << std::setprecision(3)
            << state.timeSeconds << ","
            << state.altitudeFeet << ","
            << state.speedKnots << ","
            << state.pitchDeg << ","
            << state.verticalFps << ","
            << control.throttlePercent << ","
            << control.pitchCommandDeg << "\n";

        // Advance simulation by dt
        sim.step(state, control);
    }

    std::cout << "\nSimulation complete. Log written to flight_log.csv\n";
    std::cout << "You can open it in Excel / Sheets and graph altitude vs time, etc.\n";
    return 0;
}
