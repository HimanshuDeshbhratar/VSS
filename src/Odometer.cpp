#include "OdometerManager.h"
#include "kuksa/val/v2/types.pb.h"
#include "kuksa/val/v2/val.pb.h"
#include "KuksaVehicleAdapter.h"


#include <grpcpp/client_context.h>
#include <grpcpp/grpcpp.h>
#include <kuksa/val/v2/val.grpc.pb.h>
#include <memory>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>
#include <vector>
#include <thread>

namespace kuksa {

OdometerManager::OdometerManager(std::shared_ptr<KuksaVehicleAdapter> adapter)
    : adapter_(std::move(adapter)) {}

std::string OdometerManager::makePath(const std::string &signalName) const {
    return signalName;   // base VSS path
}

// Getters
bool OdometerManager::getBoolSignal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.bool_();
    return false;
}

float OdometerManager::getFloatSignal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.float_();
    return 0.0f;
}

int32_t OdometerManager::getInt32Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.int32();
    return 0;
}

int64_t OdometerManager::getInt64Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.int64();
    return 0;
}

uint8_t OdometerManager::getUint8Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return static_cast<uint8_t>(value.uint32());
    return 0;
}

uint32_t OdometerManager::getUint32Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.uint32();
    return 0;
}

uint64_t OdometerManager::getUint64Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.uint64();
    return 0;
}

std::string OdometerManager::getStringSignal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.string();
    return "";
}

// Setters
bool OdometerManager::setBoolSignal(const std::string &name, bool value) {
    val::v2::Value v; v.set_bool_(value);
    return adapter_->publishValue(makePath(name), v);
}

bool OdometerManager::setFloatSignal(const std::string &name, float value) {
    val::v2::Value v; v.set_float_(value);
    return adapter_->publishValue(makePath(name), v);
}

bool OdometerManager::setInt32Signal(const std::string &name, int32_t value) {
    val::v2::Value v; v.set_int32(value);
    return adapter_->publishValue(makePath(name), v);
}

bool OdometerManager::setInt64Signal(const std::string &name, int64_t value) {
    val::v2::Value v; v.set_int64(value);
    return adapter_->publishValue(makePath(name), v);
}

bool OdometerManager::setUint8Signal(const std::string &name, uint8_t value) {
    val::v2::Value v; v.set_uint32(static_cast<uint32_t>(value));
    return adapter_->publishValue(makePath(name), v);
}

bool OdometerManager::setUint32Signal(const std::string &name, uint32_t value) {
    val::v2::Value v; v.set_uint32(value);
    return adapter_->publishValue(makePath(name), v);
}

bool OdometerManager::setUint64Signal(const std::string &name, uint64_t value) {
    val::v2::Value v; v.set_uint64(value);
    return adapter_->publishValue(makePath(name), v);
}

bool OdometerManager::setStringSignal(const std::string &name, const std::string &value) {
    val::v2::Value v; v.set_string(value);
    return adapter_->publishValue(makePath(name), v);
}



void OdometerManager::subscribeSignal(OdometerSignal signal, kuksaCallbackV2 callback) {
    std::vector<std::string> paths = { toVSSPath(signal) };
    adapter_->subscribe(paths, callback);
}

bool OdometerManager::publishSignal(OdometerSignal signal, const kuksa::val::v2::Value &value) {
    return adapter_->publishValue(toVSSPath(signal), value);
}

// -------- ENUM-BASED METHODS --------

float OdometerManager::getSignalValue(OdometerSignal signal) {
    kuksa::val::v2::Value val = getRawSignalValue(signal);
 if (val.has_float_()) return val.float_();
    if (val.has_uint32()) return static_cast<float>(val.uint32());
    if (val.has_bool_()) return val.bool_() ? 1.0f : 0.0f;

    return 0.0f; 



   // return getFloatSignal(toVSSPath(signal));
}

bool OdometerManager::getBoolValue(OdometerSignal signal) {
     kuksa::val::v2::Value val = getRawSignalValue(signal);

    if (val.has_bool_()) return val.bool_();
    if (val.has_uint32()) return (val.uint32() != 0);
    if (val.has_float_()) return (val.float_() > 0.5f);

    return false;
   // return getBoolSignal(toVSSPath(signal));
}

bool OdometerManager::setSignalValue(OdometerSignal signal, float value) {
    kuksa::val::v2::Value v;
    v.set_float_(value);
    //return setFloatSignal(toVSSPath(signal),v);
    
    return adapter_->publishValue(toVSSPath(signal), v);
}

std::string OdometerManager::getUnit(OdometerSignal signal) {
    return adapter_->getUnitForSignal(toVSSPath(signal));
}

bool OdometerManager::setSignalValue(OdometerSignal signal, const kuksa::val::v2::Value &val) {
    std::string path = toVSSPath(signal);
    return adapter_->publishValue(path, val);  // directly publish with correct type
}


kuksa::val::v2::Value OdometerManager::getRawSignalValue(OdometerSignal signal) {
    kuksa::val::v2::Value value;
    std::string path = toVSSPath(signal);

    // Call adapter with output reference
    adapter_->getValue(path, value);

    return value;  //  return the filled Value object
}

} // namespace kuksa
