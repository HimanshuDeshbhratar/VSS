#ifndef BATTERY_SIGNALS_H
#define BATTERY_SIGNALS_H

#include <string>

namespace kuksa {

enum class FuelSignal {
    TotalFuelLevelPercent,
    TotalFuelLevelTank2Percent,
    TotalFuelLevelPercentInvalid,
    TotalFuelLevelTank2PercentInvalid,
    Checksum,
    AliveRollingCount
};

inline std::string toVSSPath(FuelSignal signal) {
    std::string base = "GM_VSS.CAN_5_Cluster.FuelInfo_MSG_On_CAN_5_Cluster.";
    switch (signal) {
        case FuelSignal::TotalFuelLevelPercent: return base + "FI_FiltdDispTotFlLvlPct";
        case FuelSignal::TotalFuelLevelTank2Percent: return base + "FI_FiltdDispTotFlLvlTnk2Pct";
        case FuelSignal::TotalFuelLevelPercentInvalid: return base + "FI_FiltdDispTotFlLvlPct_Inv";
        case FuelSignal::TotalFuelLevelTank2PercentInvalid: return base + "FI_FiltdDispTotFlLvlTnk2Pct_Inv";
        case FuelSignal::Checksum: return base + "FI_CS";
        case FuelSignal::AliveRollingCount: return base + "FI_ARC";
        default: return "";
    }
}


} // namespace kuksa
#endif
