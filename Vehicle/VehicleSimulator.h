#pragma once

#include <atomic>
#include <chrono>
#include <random>
#include <string>
#include <thread>
#include <utility>

#include "FleetManager.h"

// Encapsulates a simulation thread that updates a vehicle's telemetry.
class VehicleSimulator {
public:
    VehicleSimulator(FleetManager& manager, std::string vehicleId)
        : manager_(manager), vehicleId_(std::move(vehicleId)), shouldRun_(false) {}

    // Non-copyable (holds thread and atomic)
    VehicleSimulator(const VehicleSimulator&) = delete;
    VehicleSimulator& operator=(const VehicleSimulator&) = delete;

    // Movable for storage in vectors (only safe when not started)
    VehicleSimulator(VehicleSimulator&& other) noexcept
        : manager_(other.manager_), vehicleId_(std::move(other.vehicleId_)), shouldRun_(other.shouldRun_.load()), worker_() {}
    VehicleSimulator& operator=(VehicleSimulator&&) = delete;

    // Start the simulator thread.
    void start() {
        shouldRun_.store(true);
        worker_ = std::thread([this]() { this->runLoop(); });
    }

    // Stop and join the simulator thread.
    void stop() {
        shouldRun_.store(false);
        if (worker_.joinable()) {
            worker_.join();
        }
    }

    ~VehicleSimulator() { stop(); }

private:
    void runLoop() {
        std::mt19937_64 rng(std::random_device{}());
        std::uniform_real_distribution<double> speed(0.0, 130.0);
        std::uniform_real_distribution<double> temp(70.0, 120.0);
        std::uniform_real_distribution<double> fuel(0.0, 100.0);

        while (shouldRun_.load()) {
            manager_.updateVehicleTelemetry(vehicleId_, speed(rng), temp(rng), fuel(rng));
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    FleetManager& manager_;
    std::string vehicleId_;
    std::atomic<bool> shouldRun_;
    std::thread worker_;
};


