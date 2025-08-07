#ifndef Odometer_SIGNALS_H
#define Odometer_SIGNALS_H

#include <string>

namespace kuksa {
    
enum class OdometerSignal {
    MAC,
    FreshnessCounter,
    OdometerValueAuthenticated,
    Filler,
    RemoteVehicleStartRequested,
    SnowPlowLowBeamDisableRequested,
    OdometerValueInvalid
};

inline std::string toVSSPath(OdometerSignal signal) {
    std::string base = "GM_VSS.CAN_5_Cluster.VehOdoDispVal_Prtctd_MSG_On_CAN_5_Cluster.";
    switch (signal) {
        case OdometerSignal::MAC: return base + "VODVP_MAC";
        case OdometerSignal::FreshnessCounter: return base + "VODVP_FCnt";
        case OdometerSignal::OdometerValueAuthenticated: return base + "VODVP_VehOdoDispValAuth";
        case OdometerSignal::Filler: return base + "VODVP_Filler";
        case OdometerSignal::RemoteVehicleStartRequested: return base + "UpftrRmtVehStrtReqd";
        case OdometerSignal::SnowPlowLowBeamDisableRequested: return base + "UpftrSnwPlwLoBmDsblReqd";
        case OdometerSignal::OdometerValueInvalid: return base + "VODVP_VehOdoDispValAuth_Inv";
        default: return "";
    }
}

} // namespace kuksa
#endif
