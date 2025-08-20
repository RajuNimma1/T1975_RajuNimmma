/**
 * @file Vehicle.h
 * @brief Declares the Vehicle class representing a single vehicle telemetry snapshot.
 */
#pragma once

#include <string>

/**
 * @class Vehicle
 * @brief Represents a single vehicle's telemetry snapshot.
 *
 * Immutable after construction to simplify reasoning and thread-safety.
 */
class Vehicle {
public:
    /**
     * @brief Construct a Vehicle with telemetry values.
     * @param id Unique identifier of the vehicle.
     * @param speedKph Speed in kilometers per hour.
     * @param temperatureC Engine or coolant temperature in Celsius.
     * @param fuelPercent Remaining fuel as percentage [0,100].
     */
    Vehicle(std::string id, double speedKph, double temperatureC, double fuelPercent);

    /** @brief Get the vehicle identifier. */
    const std::string& getId() const noexcept;
    /** @brief Get the speed in kilometers per hour. */
    double getSpeedKph() const noexcept;
    /** @brief Get the temperature in Celsius. */
    double getTemperatureC() const noexcept;
    /** @brief Get the remaining fuel percentage. */
    double getFuelPercent() const noexcept;

    /** @brief Check if temperature exceeds threshold. */
    bool isOverheating(double thresholdC) const noexcept;
    /** @brief Check if fuel is below threshold. */
    bool isLowFuel(double thresholdPercent) const noexcept;

private:
    std::string id_;
    double speedKph_;
    double temperatureC_;
    double fuelPercent_;
};


