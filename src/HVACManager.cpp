#include "HVACManager.h"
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
#include<HVACSignals.h>


namespace kuksa {

HVACManager::HVACManager(std::shared_ptr<KuksaVehicleAdapter> adapter)
    : adapter_(std::move(adapter)) {}

// Keep for backward compatibility (for raw strings)
std::string HVACManager::makePath(const std::string &signalName) const {
    return "Vehicle.Cabin.HVAC." + signalName;
}

// -------- STRING-BASED GETTERS (unchanged, but no extra prefix if full path is passed) --------
bool HVACManager::getBoolSignal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(name, value)) {
        return value.bool_();
    }
    return false;
}

float HVACManager::getFloatSignal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(name, value) && value.has_float_()) {
        return value.float_();
    }
    return 0.0f;
}

int32_t HVACManager::getInt32Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(name, value) && value.has_int32()) {
        return value.int32();
    }
    return 0;
}

int64_t HVACManager::getInt64Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(name, value) && value.has_int64()) {
        return value.int64();
    }
    return 0;
}

uint8_t HVACManager::getUint8Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(name, value)) {
        return static_cast<uint8_t>(value.uint32());
    }
    return 0;
}

uint32_t HVACManager::getUint32Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(name, value) && value.has_uint32()) {
        return value.uint32();
    }
    return 0;
}

uint64_t HVACManager::getUint64Signal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(name, value) && value.has_uint64()) {
        return value.uint64();
    }
    return 0;
}

std::string HVACManager::getStringSignal(const std::string &name) {
    val::v2::Value value;
    if (adapter_->getValue(name, value)) {
        return value.string();
    }
    return "";
}

// -------- STRING-BASED SETTERS (unchanged, no extra prefix) --------
bool HVACManager::setBoolSignal(const std::string &name, bool value) {
    val::v2::Value v;
    v.set_bool_(value);
    return adapter_->publishValue(name, v);
}

bool HVACManager::setFloatSignal(const std::string &name, float value) {
    val::v2::Value v;
    v.set_float_(value);
    return adapter_->publishValue(name, v);
}

bool HVACManager::setInt32Signal(const std::string &name, int32_t value) {
    val::v2::Value v;
    v.set_int32(value);
    return adapter_->publishValue(name, v);
}

bool HVACManager::setInt64Signal(const std::string &name, int64_t value) {
    val::v2::Value v;
    v.set_int64(value);
    return adapter_->publishValue(name, v);
}

bool HVACManager::setUint8Signal(const std::string &name, uint8_t value) {
    val::v2::Value v;
    v.set_uint32(static_cast<uint32_t>(value));
    return adapter_->publishValue(name, v);
}

bool HVACManager::setUint32Signal(const std::string &name, uint32_t value) {
    val::v2::Value v;
    v.set_uint32(value);
    return adapter_->publishValue(name, v);
}

bool HVACManager::setUint64Signal(const std::string &name, uint64_t value) {
    val::v2::Value v;
    v.set_uint64(value);
    return adapter_->publishValue(name, v);
}

bool HVACManager::setStringSignal(const std::string &name, const std::string &value) {
    val::v2::Value v;
    v.set_string(value);
    return adapter_->publishValue(name, v);
}



void HVACManager::subscribeSignal(HVACSignal signal, kuksaCallbackV2 callback) {
    std::vector<std::string> paths = { toVSSPath(signal) };
    adapter_->subscribe(paths, callback);
}

bool HVACManager::publishSignal(HVACSignal signal, const kuksa::val::v2::Value &value) {
    return adapter_->publishValue(toVSSPath(signal), value);
}



// -------- ENUM-BASED METHODS --------


float HVACManager::getSignalValue(HVACSignal signal) {
    kuksa::val::v2::Value val = getRawSignalValue(signal);
 if (val.has_float_()) return val.float_();
    if (val.has_uint32()) return static_cast<float>(val.uint32());
    if (val.has_bool_()) return val.bool_() ? 1.0f : 0.0f;

    return 0.0f; 



   // return getFloatSignal(toVSSPath(signal));
}

bool HVACManager::getBoolValue(HVACSignal signal) {
     kuksa::val::v2::Value val = getRawSignalValue(signal);

    if (val.has_bool_()) return val.bool_();
    if (val.has_uint32()) return (val.uint32() != 0);
    if (val.has_float_()) return (val.float_() > 0.5f);

    return false;
   // return getBoolSignal(toVSSPath(signal));
}

bool HVACManager::setSignalValue(HVACSignal signal, float value) {
    kuksa::val::v2::Value v;
    v.set_float_(value);
    //return setFloatSignal(toVSSPath(signal),v);
    
    return adapter_->publishValue(toVSSPath(signal), v);
}

// bool HVACManager::setBoolValue(HVACSignal signal, bool value) {
//     return setBoolSignal(toVSSPath(signal), value);
// }

bool HVACManager::setBoolValue(HVACSignal signal, bool value) {
    kuksa::val::v2::Value valObj;       // ✅ create Value object
    valObj.set_bool_(value);            // ✅ set boolean value
    std::string path = toVSSPath(signal);
    return adapter_->publishValue(path, valObj);  // ✅ correct call
}


std::string HVACManager::getUnit(HVACSignal signal) {
    return adapter_->getUnitForSignal(toVSSPath(signal));
}

bool HVACManager::setSignalValue(HVACSignal signal, const kuksa::val::v2::Value &val) {
    std::string path = toVSSPath(signal);
    return adapter_->publishValue(path, val);  // directly publish with correct type
}


kuksa::val::v2::Value HVACManager::getRawSignalValue(HVACSignal signal) {
    kuksa::val::v2::Value value;
    std::string path = toVSSPath(signal);

    // Call adapter with output reference
    adapter_->getValue(path, value);

    return value;  //  return the filled Value object
}


} 
