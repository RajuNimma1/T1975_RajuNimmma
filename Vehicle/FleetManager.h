/**
 * @file FleetManager.h
 * @brief Declares fleet aggregation and alert rule interfaces.
 */
#pragma once

#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "Vehicle.h"

/**
 * @struct FleetConfig
 * @brief Configuration for fleet-level alert thresholds.
 */
struct FleetConfig {
    double overheatThresholdC;
    double lowFuelThresholdPercent;
};

/**
 * @interface IAlertRule
 * @brief Strategy interface for evaluating alerts on a vehicle.
 *
 * Open/Closed Principle: add new rules without modifying FleetManager.
 */
class IAlertRule {
public:
    virtual ~IAlertRule() = default;
    /**
     * @brief Evaluate an alert message for a vehicle.
     * @param v Vehicle to evaluate.
     * @return Alert message, or empty string if no alert.
     */
    virtual std::string evaluate(const Vehicle& v) const = 0; // empty string means no alert
};

/**
 * @class OverheatRule
 * @brief Concrete rule that triggers when temperature exceeds a threshold.
 */
class OverheatRule final : public IAlertRule {
public:
    explicit OverheatRule(double thresholdC) : thresholdC_(thresholdC) {}
    std::string evaluate(const Vehicle& v) const override;
private:
    double thresholdC_;
};

/**
 * @class LowFuelRule
 * @brief Concrete rule that triggers when fuel drops below a threshold.
 */
class LowFuelRule final : public IAlertRule {
public:
    explicit LowFuelRule(double thresholdPercent) : thresholdPercent_(thresholdPercent) {}
    std::string evaluate(const Vehicle& v) const override;
private:
    double thresholdPercent_;
};

/**
 * @class FleetManager
 * @brief Aggregates vehicles, computes averages, and evaluates alerts.
 */
class FleetManager {
public:
    /** Default alert thresholds. */
    static constexpr double kDefaultOverheatC = 110.0;
    static constexpr double kDefaultLowFuelPercent = 15.0;

    /** @brief Construct a FleetManager with default alert rules. */
    FleetManager();

    /** @brief Construct a FleetManager with custom thresholds. */
    explicit FleetManager(const FleetConfig& config);

    /** @brief Add a vehicle sample to the fleet. */
    void addVehicle(const Vehicle& vehicle);
    /** @brief Access all vehicles currently stored. */
    const std::vector<Vehicle>& getVehicles() const noexcept;

    /** @brief Average speed across the fleet. */
    double averageSpeed() const;
    /** @brief Average temperature across the fleet. */
    double averageTemperature() const;
    /** @brief Average fuel percentage across the fleet. */
    double averageFuel() const;

    /**
     * @brief Evaluate all alert rules for a given vehicle.
     * @param v Vehicle to evaluate.
     * @return A list of alert messages (empty if none).
     */
    std::vector<std::string> evaluateAlerts(const Vehicle& v) const;

    /**
     * @brief Load vehicles from a CSV file (id,speed,temperature,fuel).
     * @throws std::runtime_error on file errors or when dataset is empty.
     */
    void loadFromCsv(const std::string& csvPath);

    /**
     * @brief Thread-safe update of a vehicle's telemetry by id.
     * @return true if a vehicle with the given id was found and updated.
     */
    bool updateVehicleTelemetry(const std::string& id, double speedKph, double temperatureC, double fuelPercent);

    /**
     * @brief Snapshot copy of all vehicles for safe iteration without holding locks.
     */
    std::vector<Vehicle> snapshotVehicles() const;

private:
    std::vector<Vehicle> vehicles_;
    std::vector<std::unique_ptr<IAlertRule>> alertRules_;
    mutable std::mutex mutex_;

    static bool parseCsvLine(const std::string& line, std::string& id, double& speed, double& temp, double& fuel);
};


