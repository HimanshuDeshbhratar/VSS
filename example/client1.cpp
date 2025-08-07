#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <memory>
#include "kuksa/val/v2/val.pb.h"
#include "kuksa/val/v2/types.pb.h"
#include "HVACManager.h"
#include "KuksaVehicleAdapter.h"


#include "OdometerManager.h"
#include "FuelManager.h"
#include<HVACSignals.h>
#include<FuelSignals.h>
#include<OdometerSignals.h>
#include <sstream>


using namespace kuksa;


HVACSignal toHVACSignal(const std::string &name) {
    if (name == "BlowerLevelFront") return HVACSignal::BlowerLevelFront;
    if (name == "BlowerLevelChangeFront") return HVACSignal::BlowerLevelChangeFront;
    if (name == "FrontRearPowerSetting") return HVACSignal::FrontRearPowerSetting;
    if (name == "FrontPowerSettingChange") return HVACSignal::FrontPowerSettingChange;
    if (name == "FrontAutoSettingChange") return HVACSignal::FrontAutoSettingChange;
    if (name == "CompressorSettingChange") return HVACSignal::CompressorSettingChange;
    if (name == "CompressorSetting") return HVACSignal::CompressorSetting;
    if (name == "BlowerLevelFrontActive") return HVACSignal::BlowerLevelFrontActive;
    if (name == "InternalFaultStatus") return HVACSignal::InternalFaultStatus;
    if (name == "HeaterSettingChange") return HVACSignal::HeaterSettingChange;
    if (name == "HeaterSetting") return HVACSignal::HeaterSetting;
    if (name == "MaxDefrostSettingChange") return HVACSignal::MaxDefrostSettingChange;
    if (name == "MaxDefrostSetting") return HVACSignal::MaxDefrostSetting;
    if (name == "Checksum") return HVACSignal::Checksum;
    if (name == "HeatingACSettingChange") return HVACSignal::HeatingACSettingChange;
    if (name == "AliveRollingCount") return HVACSignal::AliveRollingCount;


    // Default fallback
    return HVACSignal::BlowerLevelFront;
}


FuelSignal toFuelSignal(const std::string &name) {
    if (name == "TotalFuelLevelPercent") return FuelSignal::TotalFuelLevelPercent;
    if (name == "TotalFuelLevelTank2Percent") return FuelSignal::TotalFuelLevelTank2Percent;
    if (name == "TotalFuelLevelPercentInvalid") return FuelSignal::TotalFuelLevelPercentInvalid;
    if (name == "TotalFuelLevelTank2PercentInvalid") return FuelSignal::TotalFuelLevelTank2PercentInvalid;
    if (name == "Checksum") return FuelSignal::Checksum;
    if (name == "AliveRollingCount") return FuelSignal::AliveRollingCount;
    // Default fallback
    return FuelSignal::TotalFuelLevelPercent;
}


OdometerSignal toOdometerSignal(const std::string &name) {
    if (name == "MAC") return OdometerSignal::MAC;
    if (name == "FreshnessCounter") return OdometerSignal::FreshnessCounter;
    if (name == "OdometerValueAuthenticated") return OdometerSignal::OdometerValueAuthenticated;
    if (name == "Filler") return OdometerSignal::Filler;
    if (name == "RemoteVehicleStartRequested") return OdometerSignal::RemoteVehicleStartRequested;
    if (name == "SnowPlowLowBeamDisableRequested") return OdometerSignal::SnowPlowLowBeamDisableRequested;
    if (name == "OdometerValueInvalid") return OdometerSignal::OdometerValueInvalid;

    // Default fallback
    return OdometerSignal::MAC;
}


// //  Helper function: Capitalize first letter of each segment
// std::string capitalize(const std::string &word) {
//     if (word.empty()) return word;
//     std::string w = word;
//     w[0] = std::toupper(w[0]);
//     return w;
// }


std::string toLower(const std::string &s) {
    std::string out = s;
    for (auto &c : out) c = std::tolower(c);
    return out;
}

//  Helper function: Join remaining tokens into a dotted path
// std::string buildSignalPath(std::istringstream &iss) {
//     std::string token, signalPath;
//     while (iss >> token) {
//         if (!signalPath.empty()) signalPath += ".";
//         signalPath += capitalize(token);
//     }
//     return signalPath;
// }
inline void setValueCorrectly(const std::string &path, const std::string &input, kuksa::val::v2::Value &v) {
    if (path.find("HVACICR1_BlwLvlFrt") != std::string::npos || 
        path.find("HVACICR1_BlwLvlChgFrt") != std::string::npos || 
        path.find("FI_FiltdDispTotFlLvlPct") != std::string::npos || 
        path.find("FI_FiltdDispTotFlLvlTnk2Pct") != std::string::npos) {
        v.set_uint32(static_cast<uint32_t>(std::stoul(input)));  //  uint32
    }
    else if (path.find("Inv") != std::string::npos || 
             path.find("Upftr") != std::string::npos || 
             path.find("Reqd") != std::string::npos) {
        v.set_bool_((input == "true") || (input == "1"));          // boolean
    }
    else if (path.find("Set") != std::string::npos && path.find("HtrSet") == std::string::npos) {
        v.set_string(input);                                     //  string attributes
    }
    else {
        v.set_float_(std::stof(input));                           //  default float
    }
}


int main() {
    // Step 1: Create Adapter & Connect
    std::shared_ptr<KuksaVehicleAdapter> adapter = std::make_shared<KuksaVehicleAdapter>();
    if (!adapter->connect_v2("127.0.0.1:55555")) {
        std::cerr << " Failed to connect to Kuksa DataBroker." << std::endl;
        return 1;
    }
    std::cout << " Connected to Kuksa DataBroker.\n";

//     std::shared_ptr<KuksaVehicleAdapter> adapter = std::make_shared<KuksaVehicleAdapter>();
//     if (!adapter->connect_v2("192.168.151.221:55555")) {
//     std::cerr << "Failed to connect to Kuksa DataBroker." << std::endl;
//     return 1;
// }

// std::cout << "Connected to Kuksa DataBroker.\n";

    // Step 2: Create Managers
    HVACManager hvac(adapter);
    OdometerManager odometer(adapter);
    FuelManager fuel(adapter);

    std::string line;
    std::cout << "\n Enter commands (e.g.'set Fuel TotalFuelLevelPercent 67')\n";
    std::cout << "Type 'exit' to quit.\n";

while (true) {
    std::cout << "> ";
    std::getline(std::cin, line);
    if (line == "exit") break;

    std::istringstream iss(line);
    std::string cmd, service, signal, value;
    iss >> cmd >> service >> signal >> value;

    bool isGet = (cmd == "get");
    bool isSet = (cmd == "set");


    bool isSub = (cmd == "subscribe");
    bool isPub = (cmd == "publish");

    if (!isGet && !isSet && !isSub && !isPub) {
        std::cout << " Invalid command. Use: get/set <Service> <Signal> [value]\n";
        continue;
    }

    try {
        if (service == "HVAC") {
            HVACSignal sig = toHVACSignal(signal);

            if (isGet) {
                float val = hvac.getSignalValue(sig);
                std::cout << "🔹 " << toVSSPath(sig) << " = " << val 
                          << " " << hvac.getUnit(sig) << "\n";
            } else if (isSet) {
                if (value.empty()) {
                    std::cout << " Missing value.\n";
                    continue;
                }
                kuksa::val::v2::Value v;
                std::string path = toVSSPath(sig);
                setValueCorrectly(path, value, v);   // use helper to set correct type
                bool success = hvac.setSignalValue(sig, v);
                std::cout << (success ? "Set " : " Failed to set ") 
                        << path << " to " << value << "\n";

            }
            else if (isSub) {
        auto callback = [&](const std::string &path, const kuksa::val::v2::Value &value) {
            std::string unit = hvac.getUnit(sig);
            std::cout << "🔹[UPDATE] " << path << " = " << hvac.getUnit(sig);
            if (value.has_float_()) std::cout << value.float_();
            else if (value.has_bool_()) std::cout << (value.bool_() ? "true" : "false");
            else if (value.has_int32()) std::cout << value.int32() ;
            else if (value.has_uint32()) std::cout << value.uint32();
            else std::cout << "(unsupported)";

            if (!unit.empty()) std::cout << " " << unit;
            std::cout << "\n";
        };
        hvac.subscribeSignal(sig, callback);   // for fuel use fuel.subscribeSignal(), etc.
        std::cout << "🔹Subscribed to " << toVSSPath(sig) << "\n";
        }
        else if (isPub) {
    if (value.empty()) {
        std::cout << " Missing value for publish.\n";
        continue;
    }
    kuksa::val::v2::Value v;
    setValueCorrectly(toVSSPath(sig), value, v); // for demo: using float
    bool success = hvac.publishSignal(sig, v);  // use fuel.publishSignal() for fuel, etc.
    std::cout << (success ? "Published " : " Failed to publish ") 
              << toVSSPath(sig) << "\n";

            std::string unit = hvac.getUnit(sig);
            if (!unit.empty()) std::cout << " " << unit;
        }       

    } 
        else if (service == "Fuel") {
    FuelSignal sig = toFuelSignal(signal);

    if (isGet) {
        float val = fuel.getSignalValue(sig);
        std::cout << toVSSPath(sig) << " = " << val 
                  << " " << fuel.getUnit(sig) << "\n";
    } else if (isSet) {
        if (value.empty()) {
            std::cout << " Missing value.\n";
            continue;
        }
        float fval = std::stof(value);
        bool success = fuel.setSignalValue(sig, fval);
        std::cout << (success ? "Set " : " Failed to set ") 
                  << toVSSPath(sig) << " to " << fval << "\n";
    }
    else if (isSub) {
    auto callback = [&](const std::string &path, const kuksa::val::v2::Value &value) {
        std::string unit = fuel.getUnit(sig);
        std::cout << "🔹[UPDATE] " << path << " = ";
        if (value.has_float_()) std::cout << value.float_();
        else if (value.has_bool_()) std::cout << (value.bool_() ? "true" : "false");
        else if (value.has_int32()) std::cout << value.int32();
        else if (value.has_uint32()) std::cout << value.uint32();
        else std::cout << "(unsupported)";

        if (!unit.empty()) std::cout << " " << unit;
        std::cout << "\n";
    };
    fuel.subscribeSignal(sig, callback);   // for fuel use fuel.subscribeSignal(), etc.
    std::cout << "🔹Subscribed to " << toVSSPath(sig) << "\n";
    }
    else if (isPub) {
    if (value.empty()) {
        std::cout << " Missing value for publish.\n";
        continue;
    }
    kuksa::val::v2::Value v;
    setValueCorrectly(toVSSPath(sig), value, v);  // for demo: using float
    bool success = fuel.publishSignal(sig, v);  // use fuel.publishSignal() for fuel, etc.
    std::cout << (success ? "Published " : " Failed to publish ") 
              << toVSSPath(sig) << "\n";

              std::string unit = fuel.getUnit(sig);
            if (!unit.empty()) std::cout << " " << unit;
    }


}
else if (service == "Odometer") {
    OdometerSignal sig = toOdometerSignal(signal);

    if (isGet) {
        float val = odometer.getSignalValue(sig);
        std::cout << toVSSPath(sig) << " = " << val 
                  << " " << odometer.getUnit(sig) << "\n";
    } else if (isSet) {
        if (value.empty()) {
            std::cout << " Missing value.\n";
            continue;
        }
        float fval = std::stof(value);
        bool success = odometer.setSignalValue(sig, fval);
        std::cout << (success ? "Set " : " Failed to set ") 
                  << toVSSPath(sig) << " to " << fval << "\n";
                }
        else if (isSub) {
    auto callback = [&](const std::string &path, const kuksa::val::v2::Value &value) {
        std::string unit = odometer.getUnit(sig);
        std::cout << "🔹[UPDATE] " << path << " = ";
        if (value.has_float_()) std::cout << value.float_();
        else if (value.has_bool_()) std::cout << (value.bool_() ? "true" : "false");
        else if (value.has_int32()) std::cout << value.int32();
        else if (value.has_uint32()) std::cout << value.uint32();
        else std::cout << "(unsupported)";

        if (!unit.empty()) std::cout << " " << unit;
        std::cout << "\n";
    };
    odometer.subscribeSignal(sig, callback);   // for fuel use fuel.subscribeSignal(), etc.
    std::cout << "🔹Subscribed to " << toVSSPath(sig) << "\n";
        }
        else if (isPub) {
    if (value.empty()) {
        std::cout << " Missing value for publish.\n";
        continue;
    }
    kuksa::val::v2::Value v;
    setValueCorrectly(toVSSPath(sig), value, v);  // for demo: using float
    bool success = odometer.publishSignal(sig, v);  // use fuel.publishSignal() for fuel, etc.
    std::cout << (success ? "Published " : " Failed to publish ") 
              << toVSSPath(sig) << "\n";

    std::string unit = odometer.getUnit(sig);
    if (!unit.empty()) std::cout << " " << unit;
            }


        }
        else {
            std::cout << " Unknown service.\n";
        }
    } catch (const std::exception &e) {
        std::cout << " Error: " << e.what() << "\n";
    }
}

std::cout << "Exiting Command Client.\n";
return 0;
}




