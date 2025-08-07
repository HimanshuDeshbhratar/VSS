#ifndef Odometer_MANAGER_H
#define Odometer_MANAGER_H

#include "kuksa/val/v1/types.pb.h"
#include "kuksa/val/v2/types.pb.h"
#include "kuksa/val/v2/val.pb.h"
#include <kuksa/val/v1/val.grpc.pb.h>
#include <kuksa/val/v2/val.grpc.pb.h>

#include "KuksaVehicleAdapter.h"
#include <memory>
#include <string>
#include<OdometerSignals.h>

namespace kuksa {

class OdometerManager {
public:
    explicit OdometerManager(std::shared_ptr<KuksaVehicleAdapter> adapter);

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



void subscribeSignal(OdometerSignal signal, kuksaCallbackV2 callback);
bool publishSignal(OdometerSignal signal, const kuksa::val::v2::Value &value);


    // ---------------- ENUM-BASED GETTERS ----------------
    float getSignalValue(OdometerSignal signal);
    bool getBoolValue(OdometerSignal signal);
    kuksa::val::v2::Value getRawSignalValue(OdometerSignal signal);

    // ---------------- ENUM-BASED SETTERS ----------------
    bool setSignalValue(OdometerSignal signal, float value);
    bool setBoolValue(OdometerSignal signal, bool value);
    bool setSignalValue(OdometerSignal signal, const kuksa::val::v2::Value &val);
    // ---------------- UNIT RETRIEVAL ----------------
    std::string getUnit(OdometerSignal signal);

    
private:
    std::shared_ptr<KuksaVehicleAdapter> adapter_;
    std::string makePath(const std::string &signalName) const;
};




// class OdometerPressureManager {
// public:
//     explicit OdometerPressureManager(std::shared_ptr<KuksaVehicleAdapter> adapter);

//     // -------- ENUM-BASED GETTERS --------
//     float getSignalValue(OdometerSignal sig);
//     bool getBoolValue(OdometerSignal sig);
//     int32_t getInt32Value(OdometerSignal sig);
//     int64_t getInt64Value(OdometerSignal sig);
//     uint8_t getUint8Value(OdometerSignal sig);
//     uint32_t getUint32Value(OdometerSignal sig);
//     uint64_t getUint64Value(OdometerSignal sig);
//     std::string getStringValue(OdometerSignal sig);
//     std::string getUnit(OdometerSignal sig);

//     // -------- ENUM-BASED SETTERS --------
//     bool setSignalValue(OdometerSignal sig, float value);
//     bool setBoolValue(OdometerSignal sig, bool value);
//     bool setInt32Value(OdometerSignal sig, int32_t value);
//     bool setInt64Value(OdometerSignal sig, int64_t value);
//     bool setUint8Value(OdometerSignal sig, uint8_t value);
//     bool setUint32Value(OdometerSignal sig, uint32_t value);
//     bool setUint64Value(OdometerSignal sig, uint64_t value);
//     bool setStringValue(OdometerSignal sig, const std::string &value);

// private:
//     std::shared_ptr<KuksaVehicleAdapter> adapter_;

//     // Existing low-level string-based methods
//     bool getBoolSignal(const std::string &name);
//     float getFloatSignal(const std::string &name);
//     int32_t getInt32Signal(const std::string &name);
//     int64_t getInt64Signal(const std::string &name);
//     uint8_t getUint8Signal(const std::string &name);
//     uint32_t getUint32Signal(const std::string &name);
//     uint64_t getUint64Signal(const std::string &name);
//     std::string getStringSignal(const std::string &name);

//     bool setBoolSignal(const std::string &name, bool value);
//     bool setFloatSignal(const std::string &name, float value);
//     bool setInt32Signal(const std::string &name, int32_t value);
//     bool setInt64Signal(const std::string &name, int64_t value);
//     bool setUint8Signal(const std::string &name, uint8_t value);
//     bool setUint32Signal(const std::string &name, uint32_t value);
//     bool setUint64Signal(const std::string &name, uint64_t value);
//     bool setStringSignal(const std::string &name, const std::string &value);
// };


} // namespace kuksa

#endif // Odometer_MANAGER_H
