/**
 * @file main.cpp
 * @brief Console entry point: loads CSV telemetry, computes fleet metrics, prints alerts.
 */
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <chrono>
#include <random>
#include <iomanip>
#include <ctime>
#include <algorithm>

#include "FleetManager.h"
#include "VehicleSimulator.h"

namespace fs = std::filesystem;

// CSV parsing moved into FleetManager::loadFromCsv

/**
 * @brief Application entry point.
 */
int main(int argc, char** argv) {
    try {
        std::string csvPath = (argc > 1) ? std::string(argv[1]) : std::string("vehicles.csv");
        FleetManager manager; // default thresholds
        manager.loadFromCsv(csvPath);

        // Apply small random jitter so values change each run (display-only)
        FleetManager jittered;
        std::mt19937_64 rngJitter(std::random_device{}());
        std::uniform_real_distribution<double> speedMul(0.95, 1.05);
        std::uniform_real_distribution<double> tempDelta(-1.0, 1.0);
        std::uniform_real_distribution<double> fuelDelta(-2.0, 2.0);
        for (const auto& v : manager.getVehicles()) {
            const double s = std::max(0.0, v.getSpeedKph() * speedMul(rngJitter));
            const double t = v.getTemperatureC() + tempDelta(rngJitter);
            const double f = std::clamp(v.getFuelPercent() + fuelDelta(rngJitter), 0.0, 100.0);
            jittered.addVehicle(Vehicle{v.getId(), s, t, f});
        }
        const FleetManager& used = jittered;

        // Run header: unique each execution
        auto now = std::chrono::system_clock::now();
        std::time_t now_c = std::chrono::system_clock::to_time_t(now);
        std::tm tm_local{};
#if defined(_WIN32)
        localtime_s(&tm_local, &now_c);
#else
        localtime_r(&now_c, &tm_local);
#endif
        std::mt19937_64 rng(std::random_device{}());
        unsigned long long runId = rng();

        std::ostringstream headerTs;
        headerTs << std::put_time(&tm_local, "%Y-%m-%d %H:%M:%S");

        std::cout << "Run ID: 0x" << std::hex << runId << std::dec << "\n";
        std::cout << "Timestamp: " << headerTs.str() << "\n\n";

        std::cout.setf(std::ios::fixed);
        std::cout.precision(2);
        std::cout << "Fleet Metrics (single-thread)\n";
        std::cout << "Average Speed (kph): " << used.averageSpeed() << "\n";
        std::cout << "Average Temperature (C): " << used.averageTemperature() << "\n";
        std::cout << "Average Fuel (%): " << used.averageFuel() << "\n\n";

        std::cout << "Alerts\n";
        for (const auto& v : used.getVehicles()) {
            auto alerts = used.evaluateAlerts(v);
            if (!alerts.empty()) {
                for (const auto& msg : alerts) {
                    std::cout << v.getId() << ": " << msg << "\n";
                }
            }
        }

        // Demonstrate multi-thread updates for a short period
        std::cout << "\nStarting multi-threaded simulation...\n";
        std::vector<VehicleSimulator> simulators;
        for (const auto& v : manager.getVehicles()) {
            simulators.emplace_back(manager, v.getId());
        }
        for (auto& sim : simulators) sim.start();

        std::this_thread::sleep_for(std::chrono::seconds(1));

        for (auto& sim : simulators) sim.stop();
        std::cout << "Simulation stopped.\n\n";

        // Take a fresh snapshot after concurrent updates
        FleetManager after;
        for (const auto& v : manager.snapshotVehicles()) after.addVehicle(v);

        std::cout << "Fleet Metrics \n";
        std::cout << "Average Speed (kph): " << after.averageSpeed() << "\n";
        std::cout << "Average Temperature (C): " << after.averageTemperature() << "\n";
        std::cout << "Average Fuel (%): " << after.averageFuel() << "\n";

        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Unhandled error: " << ex.what() << "\n";
        return 2;
    }
}


