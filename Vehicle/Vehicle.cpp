#include "Vehicle.h"
/**
 * @file Vehicle.cpp
 * @brief Implements the Vehicle class.
 */

Vehicle::Vehicle(std::string id, double speedKph, double temperatureC, double fuelPercent)
    : id_(std::move(id)), speedKph_(speedKph), temperatureC_(temperatureC), fuelPercent_(fuelPercent) {}

const std::string& Vehicle::getId() const noexcept { return id_; }
double Vehicle::getSpeedKph() const noexcept { return speedKph_; }
double Vehicle::getTemperatureC() const noexcept { return temperatureC_; }
double Vehicle::getFuelPercent() const noexcept { return fuelPercent_; }

bool Vehicle::isOverheating(double thresholdC) const noexcept {
    return temperatureC_ > thresholdC;
}

bool Vehicle::isLowFuel(double thresholdPercent) const noexcept {
    return fuelPercent_ < thresholdPercent;
}


