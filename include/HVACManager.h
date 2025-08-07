#ifndef HVACMANAGER_H
#define HVACMANAGER_H

#include "kuksa/val/v1/types.pb.h"
#include "kuksa/val/v2/types.pb.h"
#include "kuksa/val/v2/val.pb.h"
#include <kuksa/val/v1/val.grpc.pb.h>
#include <kuksa/val/v2/val.grpc.pb.h>

#include "KuksaVehicleAdapter.h"
#include<HVACSignals.h>
#include <memory>
#include <string>

// namespace kuksa {

// class HVACManager {
// public:
//     explicit HVACManager(std::shared_ptr<KuksaVehicleAdapter> adapter);

//     bool isAirConditioningOn();
//     bool isHeatingOn();
//     float getCabinTemperature();
//     bool setTargetCabinTemperature(float temperature);

// private:
//     std::shared_ptr<KuksaVehicleAdapter> mAdapter;

//     // Define relevant VSS paths
//     const std::string PATH_AC_ACTIVE = "Vehicle.Cabin.HVAC.IsAirConditioningActive";
//     const std::string PATH_HEATING_ACTIVE = "Vehicle.Cabin.HVAC.IsHeatingOn";
//     const std::string PATH_CABIN_TEMP = "Vehicle.Cabin.HVAC.AmbientAirTemperature";
// };

// } // namespace kuksa

// #endif // HVACMANAGER_H



// #ifndef HVAC_MANAGER_H
// #define HVAC_MANAGER_H

// #include "KuksaVehicleAdapter.h"
// #include <string>
// #include <memory>

namespace kuksa {

class HVACManager {
public:
  explicit HVACManager(std::shared_ptr<KuksaVehicleAdapter> adapter);

  // Getters
  bool getBoolSignal(const std::string &name);
  float getFloatSignal(const std::string &name);
  int32_t getInt32Signal(const std::string &name);
  int64_t getInt64Signal(const std::string &name);
  uint8_t getUint8Signal(const std::string &name); 
  uint32_t getUint32Signal(const std::string &name);
  uint64_t getUint64Signal(const std::string &name);
  std::string getStringSignal(const std::string &name);

  // Setters
  bool setBoolSignal(const std::string &name, bool value);
  bool setFloatSignal(const std::string &name, float value);
  bool setInt32Signal(const std::string &name, int32_t value);
  bool setInt64Signal(const std::string &name, int64_t value);
  bool setUint8Signal(const std::string &name, uint8_t value);
  bool setUint32Signal(const std::string &name, uint32_t value);
  bool setUint64Signal(const std::string &name, uint64_t value);
  bool setStringSignal(const std::string &name, const std::string &value);

    // Subscribe to updates for a specific signal
void subscribeSignal(HVACSignal signal, kuksaCallbackV2 callback);

// Publish raw value (generic publish, not just set)
bool publishSignal(HVACSignal signal, const kuksa::val::v2::Value &value);

   // ---------------- ENUM-BASED GETTERS ----------------
    float getSignalValue(HVACSignal signal);
    bool getBoolValue(HVACSignal signal);
    kuksa::val::v2::Value getRawSignalValue(HVACSignal signal);

    // ---------------- ENUM-BASED SETTERS ----------------
    bool setSignalValue(HVACSignal signal, float value);
    bool setBoolValue(HVACSignal signal, bool value);
    bool setSignalValue(HVACSignal signal, const kuksa::val::v2::Value &val);

    // ---------------- UNIT RETRIEVAL ----------------
    std::string getUnit(HVACSignal signal);


private:
  std::shared_ptr<KuksaVehicleAdapter> adapter_;
  std::string makePath(const std::string &signalName) const;
};


} // namespace kuksa

#endif // HVAC_MANAGER_H
