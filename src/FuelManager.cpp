#include "FuelManager.h"
#include "kuksa/val/v2/types.pb.h"
#include "kuksa/val/v2/val.pb.h"
#include "KuksaVehicleAdapter.h"
#include <FuelSignals.h>

#include <grpcpp/client_context.h>
#include <grpcpp/grpcpp.h>
#include <kuksa/val/v2/val.grpc.pb.h>
#include <memory>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>
#include <vector>
#include <thread>

namespace kuksa {

FuelManager::FuelManager(std::shared_ptr<KuksaVehicleAdapter> adapter)
    : adapter_(std::move(adapter)) {}

std::string FuelManager::makePath(const std::string &signalName) const {
    return signalName;   // base VSS path
}

// Getters
bool FuelManager::getBoolSignal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.bool_();
    return false;
}

float FuelManager::getFloatSignal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.float_();
    return 0.0f;
}

int32_t FuelManager::getInt32Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.int32();
    return 0;
}

int64_t FuelManager::getInt64Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.int64();
    return 0;
}

uint8_t FuelManager::getUint8Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return static_cast<uint8_t>(value.uint32());
    return 0;
}

uint32_t FuelManager::getUint32Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.uint32();
    return 0;
}

uint64_t FuelManager::getUint64Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.uint64();
    return 0;
}

std::string FuelManager::getStringSignal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(makePath(name), value)) return value.string();
    return "";
}

// Setters
bool FuelManager::setBoolSignal(const std::string &name, bool value) {
    val::v2::Value v; v.set_bool_(value);
    return adapter_->publishValue(makePath(name), v);
}

bool FuelManager::setFloatSignal(const std::string &name, float value) {
    val::v2::Value v; v.set_float_(value);
    return adapter_->publishValue(makePath(name), v);
}

bool FuelManager::setInt32Signal(const std::string &name, int32_t value) {
    val::v2::Value v; v.set_int32(value);
    return adapter_->publishValue(makePath(name), v);
}

bool FuelManager::setInt64Signal(const std::string &name, int64_t value) {
    val::v2::Value v; v.set_int64(value);
    return adapter_->publishValue(makePath(name), v);
}

bool FuelManager::setUint8Signal(const std::string &name, uint8_t value) {
    val::v2::Value v; v.set_uint32(static_cast<uint32_t>(value));
    return adapter_->publishValue(makePath(name), v);
}

bool FuelManager::setUint32Signal(const std::string &name, uint32_t value) {
    val::v2::Value v; v.set_uint32(value);
    return adapter_->publishValue(makePath(name), v);
}

bool FuelManager::setUint64Signal(const std::string &name, uint64_t value) {
    val::v2::Value v; v.set_uint64(value);
    return adapter_->publishValue(makePath(name), v);
}

bool FuelManager::setStringSignal(const std::string &name, const std::string &value) {
    val::v2::Value v; v.set_string(value);
    return adapter_->publishValue(makePath(name), v);
}


void FuelManager::subscribeSignal(FuelSignal signal, kuksaCallbackV2 callback) {
    std::vector<std::string> paths = { toVSSPath(signal) };
    adapter_->subscribe(paths, callback);
}

bool FuelManager::publishSignal(FuelSignal signal, const kuksa::val::v2::Value &value) {
    return adapter_->publishValue(toVSSPath(signal), value);
}


// -------- ENUM-BASED METHODS --------

float FuelManager::getSignalValue(FuelSignal signal) {
    kuksa::val::v2::Value val = getRawSignalValue(signal);
 if (val.has_float_()) return val.float_();
    if (val.has_uint32()) return static_cast<float>(val.uint32());
    if (val.has_bool_()) return val.bool_() ? 1.0f : 0.0f;

    return 0.0f; 



   // return getFloatSignal(toVSSPath(signal));
}

bool FuelManager::getBoolValue(FuelSignal signal) {
     kuksa::val::v2::Value val = getRawSignalValue(signal);

    if (val.has_bool_()) return val.bool_();
    if (val.has_uint32()) return (val.uint32() != 0);
    if (val.has_float_()) return (val.float_() > 0.5f);

    return false;
   // return getBoolSignal(toVSSPath(signal));
}

bool FuelManager::setSignalValue(FuelSignal signal, float value) {
    kuksa::val::v2::Value v;
    v.set_float_(value);
    //return setFloatSignal(toVSSPath(signal),v);
    
    return adapter_->publishValue(toVSSPath(signal), v);
}

std::string FuelManager::getUnit(FuelSignal signal) {
    return adapter_->getUnitForSignal(toVSSPath(signal));
}

bool FuelManager::setSignalValue(FuelSignal signal, const kuksa::val::v2::Value &val) {
    std::string path = toVSSPath(signal);
    return adapter_->publishValue(path, val);  // directly publish with correct type
}


kuksa::val::v2::Value FuelManager::getRawSignalValue(FuelSignal signal) {
    kuksa::val::v2::Value value;
    std::string path = toVSSPath(signal);

    // Call adapter with output reference
    adapter_->getValue(path, value);

    return value;  //  return the filled Value object
}


} // namespace kuksa
