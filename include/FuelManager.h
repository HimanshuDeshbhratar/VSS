#ifndef Fuel_MANAGER_H
#define Fuel_MANAGER_H

#include "kuksa/val/v1/types.pb.h"
#include "kuksa/val/v2/types.pb.h"
#include "kuksa/val/v2/val.pb.h"
#include <kuksa/val/v1/val.grpc.pb.h>
#include <kuksa/val/v2/val.grpc.pb.h>

#include "KuksaVehicleAdapter.h"
#include <memory>
#include <string>
#include<FuelSignals.h>
namespace kuksa {

class FuelManager {
public:
    explicit FuelManager(std::shared_ptr<KuksaVehicleAdapter> adapter);

    // Generic Getters
    bool getBoolSignal(const std::string &name);
    float getFloatSignal(const std::string &name);
    int32_t getInt32Signal(const std::string &name);
    int64_t getInt64Signal(const std::string &name);
    uint8_t getUint8Signal(const std::string &name);
    uint32_t getUint32Signal(const std::string &name);
    uint64_t getUint64Signal(const std::string &name);
    std::string getStringSignal(const std::string &name);

    // Generic Setters
    bool setBoolSignal(const std::string &name, bool value);
    bool setFloatSignal(const std::string &name, float value);
    bool setInt32Signal(const std::string &name, int32_t value);
    bool setInt64Signal(const std::string &name, int64_t value);
    bool setUint8Signal(const std::string &name, uint8_t value);
    bool setUint32Signal(const std::string &name, uint32_t value);
    bool setUint64Signal(const std::string &name, uint64_t value);
    bool setStringSignal(const std::string &name, const std::string &value);



void subscribeSignal(FuelSignal signal, kuksaCallbackV2 callback);
bool publishSignal(FuelSignal signal, const kuksa::val::v2::Value &value);



    // ---------------- ENUM-BASED GETTERS ----------------
    float getSignalValue(FuelSignal signal);
    bool getBoolValue(FuelSignal signal);
    kuksa::val::v2::Value getRawSignalValue(FuelSignal signal);

    // ---------------- ENUM-BASED SETTERS ----------------
    bool setSignalValue(FuelSignal signal, float value);
    bool setBoolValue(FuelSignal signal, bool value);
    bool setSignalValue(FuelSignal signal, const kuksa::val::v2::Value &val);
    
    // ---------------- UNIT RETRIEVAL ----------------
    std::string getUnit(FuelSignal signal);


private:
    std::shared_ptr<KuksaVehicleAdapter> adapter_;
    std::string makePath(const std::string &signalName) const;
};


} // namespace kuksa

#endif // Fuel_MANAGER_H
