#ifndef HVAC_SIGNALS_H
#define HVAC_SIGNALS_H

#include <string>

namespace kuksa {

enum class HVACSignal {
    BlowerLevelFront,
    BlowerLevelChangeFront,
    FrontRearPowerSetting,
    FrontPowerSettingChange,
    FrontAutoSettingChange,
    CompressorSettingChange,
    CompressorSetting,
    BlowerLevelFrontActive,
    InternalFaultStatus,
    HeaterSettingChange,
    HeaterSetting,
    MaxDefrostSettingChange,
    MaxDefrostSetting,
    Checksum,
    HeatingACSettingChange,
    AliveRollingCount
};

inline std::string toVSSPath(HVACSignal signal) {
    std::string base = "GM_VSS.CAN_5_Cluster.HVACInfoCtlReq1_MSG_On_CAN_5_Cluster.";
    switch (signal) {
        case HVACSignal::BlowerLevelFront: return base + "HVACICR1_BlwLvlFrt";
        case HVACSignal::BlowerLevelChangeFront: return base + "HVACICR1_BlwLvlChgFrt";
        case HVACSignal::FrontRearPowerSetting: return base + "HVACICR1_FrtRrPwrSet";
        case HVACSignal::FrontPowerSettingChange: return base + "HVACICR1_FrtPwrSetChg";
        case HVACSignal::FrontAutoSettingChange: return base + "HVACICR1_FrtAutoSetChg";
        case HVACSignal::CompressorSettingChange: return base + "HVACICR1_CompSetChg";
        case HVACSignal::CompressorSetting: return base + "HVACICR1_CompSet";
        case HVACSignal::BlowerLevelFrontActive: return base + "HVACICR1_BlwLvlFrtActv";
        case HVACSignal::InternalFaultStatus: return base + "HVACICR1_IntrnlFltSts";
        case HVACSignal::HeaterSettingChange: return base + "HVACICR1_HtrSetChg";
        case HVACSignal::HeaterSetting: return base + "HVACICR1_HtrSet";
        case HVACSignal::MaxDefrostSettingChange: return base + "HVACICR1_MaxDefrSetChg";
        case HVACSignal::MaxDefrostSetting: return base + "HVACICR1_MaxDefrSet";
        case HVACSignal::Checksum: return base + "HVACICR1_CS";
        case HVACSignal::HeatingACSettingChange: return base + "HVACInfoCtlReqHtgACSetChg";
        case HVACSignal::AliveRollingCount: return base + "HVACICR1_ARC";
        default: return "";
    }
}

// std::string toVSSPath(HVACSignal signal);   // only declaration

// HVACSignal toHVACSignal(const std::string &name);

}// namespace kuksa
#endif
