#include "FleetManager.h"
/**
 * @file FleetManager.cpp
 * @brief Implements fleet aggregation and alert rule strategies.
 */

#include <fstream>
#include <numeric>
#include <sstream>
#include <stdexcept>

std::string OverheatRule::evaluate(const Vehicle& v) const {
    if (v.getTemperatureC() > thresholdC_) {
        return "Critical Overheating";
    }
    return {};
}

std::string LowFuelRule::evaluate(const Vehicle& v) const {
    if (v.getFuelPercent() < thresholdPercent_) {
        return "Low Fuel Warning";
    }
    return {};
}

FleetManager::FleetManager() : FleetManager(FleetConfig{ kDefaultOverheatC, kDefaultLowFuelPercent }) {}

FleetManager::FleetManager(const FleetConfig& config) {
    alertRules_.emplace_back(std::make_unique<OverheatRule>(config.overheatThresholdC));
    alertRules_.emplace_back(std::make_unique<LowFuelRule>(config.lowFuelThresholdPercent));
}

void FleetManager::addVehicle(const Vehicle& vehicle) {
    vehicles_.push_back(vehicle);
}

const std::vector<Vehicle>& FleetManager::getVehicles() const noexcept { return vehicles_; }

double FleetManager::averageSpeed() const {
    if (vehicles_.empty()) throw std::runtime_error("empty dataset: no vehicles to average speed");
    double sum = 0.0;
    for (const auto& v : vehicles_) sum += v.getSpeedKph();
    return sum / static_cast<double>(vehicles_.size());
}

double FleetManager::averageTemperature() const {
    if (vehicles_.empty()) throw std::runtime_error("empty dataset: no vehicles to average temperature");
    double sum = 0.0;
    for (const auto& v : vehicles_) sum += v.getTemperatureC();
    return sum / static_cast<double>(vehicles_.size());
}

double FleetManager::averageFuel() const {
    if (vehicles_.empty()) throw std::runtime_error("empty dataset: no vehicles to average fuel");
    double sum = 0.0;
    for (const auto& v : vehicles_) sum += v.getFuelPercent();
    return sum / static_cast<double>(vehicles_.size());
}

std::vector<std::string> FleetManager::evaluateAlerts(const Vehicle& v) const {
    std::vector<std::string> messages;
    messages.reserve(alertRules_.size());
    for (const auto& rulePtr : alertRules_) {
        std::string msg = rulePtr->evaluate(v);
        if (!msg.empty()) messages.push_back(std::move(msg));
    }
    return messages;
}

bool FleetManager::parseCsvLine(const std::string& line, std::string& id, double& speed, double& temp, double& fuel) {
    std::stringstream ss(line);
    std::string field;

    if (!std::getline(ss, id, ',')) return false;
    if (!std::getline(ss, field, ',')) return false;
    try { speed = std::stod(field); } catch (...) { return false; }
    if (!std::getline(ss, field, ',')) return false;
    try { temp = std::stod(field); } catch (...) { return false; }
    if (!std::getline(ss, field, ',')) return false;
    try { fuel = std::stod(field); } catch (...) { return false; }
    return true;
}

void FleetManager::loadFromCsv(const std::string& csvPath) {
    std::ifstream file(csvPath);
    if (!file.is_open()) {
        throw std::runtime_error("failed to open CSV: " + csvPath);
    }

    std::string line;
    bool first = true;
    size_t countBefore = vehicles_.size();
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (first) {
            first = false;
            if (line.find("id") != std::string::npos) {
                // header, skip
                continue;
            }
        }
        std::string id; double speed{}, temp{}, fuel{};
        if (parseCsvLine(line, id, speed, temp, fuel)) {
            std::lock_guard<std::mutex> lock(mutex_);
            vehicles_.emplace_back(id, speed, temp, fuel);
        }
    }

    if (vehicles_.size() == countBefore) {
        throw std::runtime_error("empty dataset: no valid rows loaded from CSV");
    }
}

bool FleetManager::updateVehicleTelemetry(const std::string& id, double speedKph, double temperatureC, double fuelPercent) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto& v : vehicles_) {
        if (v.getId() == id) {
            // Reconstruct immutable Vehicle with updated values
            v = Vehicle{id, speedKph, temperatureC, fuelPercent};
            return true;
        }
    }
    return false;
}

std::vector<Vehicle> FleetManager::snapshotVehicles() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return vehicles_;
}


