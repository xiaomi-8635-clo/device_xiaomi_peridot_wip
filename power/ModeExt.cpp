// AUTO GENERATED. Do not edit by hand.
#define LOG_TAG "qtipower-ext-peridot"

#include <aidl/android/hardware/power/Boost.h>
#include <aidl/android/hardware/power/Mode.h>
#include <android-base/logging.h>
#include <fcntl.h>
#include <unistd.h>

#include <array>
#include <cstring>
#include <mutex>
#include <string>

#include "utils.h"

namespace aidl::android::hardware::power::impl {
namespace {

struct DirectNode { const char* path; const char* def; bool optional; bool warned; };
struct DirectWrite { int node; const char* value; };
struct ModeDef {
    Mode mode; const char* name; int priority;
    const int* lock; int lockLen;           // opcode,value pairs
    const DirectWrite* writes; int writeLen;
    const Mode* masks; int maskLen;
    const Boost* boostMasks; int boostMaskLen;
};

DirectNode gNodes[] = {
    {"/dev/cpuset/hal-display/cpus", "0-2", false, false},  // CpusetHalDisplay
    {"/sys/devices/system/cpu/bus_dcvs/DDR/24091000.qcom,bwmon-ddr/hist_memory", "20", false, false},  // DdrBwHistMemory
    {"/sys/devices/system/cpu/bus_dcvs/DDR/24091000.qcom,bwmon-ddr/hyst_length", "4", false, false},  // DdrBwHystLength
    {"/sys/devices/system/cpu/bus_dcvs/DDR/24091000.qcom,bwmon-ddr/hyst_trigger_count", "3", false, false},  // DdrBwHystTriggerCount
    {"/sys/devices/system/cpu/bus_dcvs/LLCC/240b7400.qcom,bwmon-llcc/hist_memory", "20", false, false},  // LlccBwHistMemory
    {"/sys/devices/system/cpu/bus_dcvs/LLCC/240b7400.qcom,bwmon-llcc/hyst_length", "4", false, false},  // LlccBwHystLength
    {"/sys/devices/system/cpu/bus_dcvs/LLCC/240b7400.qcom,bwmon-llcc/hyst_trigger_count", "3", false, false},  // LlccBwHystTriggerCount
    {"/sys/devices/system/cpu/qcom_lpm/parameters/prediction_disabled", "0", false, false},  // PredictionDisabled
    {"/proc/sys/walt/sched_group_downmigrate", "85", false, false},  // SchedGroupDown
    {"/proc/sys/kernel/sched_util_clamp_min_rt_default", "0", false, false},  // SchedRtBoost
    {"/sys/devices/system/cpu/qcom_lpm/parameters/sleep_disabled", "0", false, false},  // SleepDisabled
    {"/sys/block/sda/queue/read_ahead_kb", "128", false, false},  // UfsReadAhead
    {"/sys/block/sda/queue/scheduler", "mq-deadline", false, false},  // UfsScheduler
    {"/proc/sys/walt/sched_util_busy_hyst_cpu_ns", "0 0 0 0 0 0 0 0", false, false},  // WaltBusyHystCpuNs
    {"/proc/sys/walt/sched_downmigrate", "75 85", true, false},  // WaltSchedDownmigrate
    {"/proc/sys/walt/sched_upmigrate", "90 100", true, false},  // WaltSchedUpmigrate
};
constexpr int kNumNodes = 16;

constexpr int kDISPLAY_INACTIVELock[] = {
    0x42810000, 255,  // GPUMaxFreq
    0x4282C000, 40,  // GPUIdleTimer
    0x43C18000, 0,  // WaltSchedHeavyNr
    0x41000000, 1,  // CoreCtlMinCoresLittle
    0x41000200, 0,  // CoreCtlMinCoresPrime
    0x40C00000, 0,  // WaltSchedBoost
    0x43034000, 33,  // DdrBwSampleMs
    0x4183C000, 33,  // LlccBwSampleMs
    0x43020000, 80,  // DdrBwIoPercent
    0x41834000, 80,  // LlccBwIoPercent
    0x43C0C000, 30,  // WaltSchedIdleEnough
    0x40CE8000, 0,  // UclampTALatency
};
constexpr DirectWrite kDISPLAY_INACTIVEWrites[] = {
    {10, "0"},  // SleepDisabled
    {7, "0"},  // PredictionDisabled
    {1, "20"},  // DdrBwHistMemory
    {4, "20"},  // LlccBwHistMemory
    {3, "3"},  // DdrBwHystTriggerCount
    {6, "3"},  // LlccBwHystTriggerCount
    {13, "0 0 0 0 0 0 0 0"},  // WaltBusyHystCpuNs
    {15, "90 100"},  // WaltSchedUpmigrate
    {14, "75 85"},  // WaltSchedDownmigrate
    {2, "0"},  // DdrBwHystLength
    {5, "0"},  // LlccBwHystLength
    {0, "0-2"},  // CpusetHalDisplay
};
constexpr int kGAMELock[] = {
    0x42810000, 950,  // GPUMaxFreq
    0x4280C000, 353,  // GPUMinFreq
    0x40CAC000, 50,  // UclampTAMin
    0x41000100, 4,  // CoreCtlMinCoresBig
    0x4282C000, 80,  // GPUIdleTimer
    0x41440100, 70,  // Cpu3WaltHispeedLoad
    0x41440200, 75,  // Cpu7WaltHispeedLoad
    0x41448200, 8000,  // Cpu7WaltDownRateLimitUs
    0x4303C000, 2092000,  // DdrBwMinFreq
    0x41844000, 600000,  // LlccBwMinFreq
    0x4349C000, 1209600,  // L3MinFreq
    0x40400000, 44,  // PMQoSCpuDmaLatency
    0x40CE8000, 1,  // UclampTALatency
    0x43020000, 40,  // DdrBwIoPercent
    0x41834000, 40,  // LlccBwIoPercent
    0x43C0C000, 0,  // WaltSchedIdleEnough
    0x40C7C000, 51,  // SchedMinTaskUtilForBoost
    0x40C78000, 35,  // SchedMinTaskUtilForColoc
    0x40CFC000, 51,  // SchedMinTaskUtilForUclamp
    0x43034000, 4,  // DdrBwSampleMs
    0x4183C000, 4,  // LlccBwSampleMs
    0x43C18000, 2,  // WaltSchedHeavyNr
};
constexpr DirectWrite kGAMEWrites[] = {
    {13, "5000000 5000000 5000000 5000000 5000000 5000000 5000000 4000000"},  // WaltBusyHystCpuNs
    {15, "65 85"},  // WaltSchedUpmigrate
    {14, "45 60"},  // WaltSchedDownmigrate
    {1, "20"},  // DdrBwHistMemory
    {4, "20"},  // LlccBwHistMemory
    {3, "3"},  // DdrBwHystTriggerCount
    {6, "3"},  // LlccBwHystTriggerCount
    {2, "10"},  // DdrBwHystLength
    {5, "10"},  // LlccBwHystLength
    {9, "128"},  // SchedRtBoost
    {12, "none"},  // UfsScheduler
    {11, "1024"},  // UfsReadAhead
    {0, "0-6"},  // CpusetHalDisplay
    {8, "35"},  // SchedGroupDown
};
constexpr Mode kGAMEMasks[] = {Mode::LAUNCH, Mode::EXPENSIVE_RENDERING};
constexpr Boost kGAMEBoostMasks[] = {Boost::INTERACTION};
constexpr int kCAMERA_STREAMING_HIGHLock[] = {
    0x4303C000, 1555000,  // DdrBwMinFreq
    0x41844000, 933000,  // LlccBwMinFreq
    0x40810200, 2150400,  // CPUBigPlusClusterMinFreq
    0x40810100, 1497600,  // CPUBigClusterMinFreq
};
constexpr int kCAMERA_STREAMING_MIDLock[] = {
    0x4303C000, 768000,  // DdrBwMinFreq
    0x41844000, 806000,  // LlccBwMinFreq
    0x40810100, 1286400,  // CPUBigClusterMinFreq
};
constexpr int kCAMERA_STREAMING_LOWLock[] = {
    0x4303C000, 768000,  // DdrBwMinFreq
    0x41844000, 806000,  // LlccBwMinFreq
    0x40810100, 1286400,  // CPUBigClusterMinFreq
};

ModeDef gModes[] = {
    {Mode::DISPLAY_INACTIVE, "DISPLAY_INACTIVE", 30, kDISPLAY_INACTIVELock, (int)(sizeof(kDISPLAY_INACTIVELock) / sizeof(int)), kDISPLAY_INACTIVEWrites, (int)(sizeof(kDISPLAY_INACTIVEWrites) / sizeof(DirectWrite)), nullptr, 0, nullptr, 0},
    {Mode::GAME, "GAME", 20, kGAMELock, (int)(sizeof(kGAMELock) / sizeof(int)), kGAMEWrites, (int)(sizeof(kGAMEWrites) / sizeof(DirectWrite)), kGAMEMasks, (int)(sizeof(kGAMEMasks) / sizeof(Mode)), kGAMEBoostMasks, (int)(sizeof(kGAMEBoostMasks) / sizeof(Boost))},
    {Mode::CAMERA_STREAMING_HIGH, "CAMERA_STREAMING_HIGH", 12, kCAMERA_STREAMING_HIGHLock, (int)(sizeof(kCAMERA_STREAMING_HIGHLock) / sizeof(int)), nullptr, 0, nullptr, 0, nullptr, 0},
    {Mode::CAMERA_STREAMING_MID, "CAMERA_STREAMING_MID", 11, kCAMERA_STREAMING_MIDLock, (int)(sizeof(kCAMERA_STREAMING_MIDLock) / sizeof(int)), nullptr, 0, nullptr, 0, nullptr, 0},
    {Mode::CAMERA_STREAMING_LOW, "CAMERA_STREAMING_LOW", 10, kCAMERA_STREAMING_LOWLock, (int)(sizeof(kCAMERA_STREAMING_LOWLock) / sizeof(int)), nullptr, 0, nullptr, 0, nullptr, 0},
};
constexpr int kNumModes = (int)(sizeof(gModes) / sizeof(gModes[0]));

std::mutex gLock;
std::array<bool, kNumModes> gActive{};
std::array<int, kNumModes> gHandle{};   // perf lock handle, 0 = none
std::array<const char*, kNumNodes + 1> gApplied{};  // last value written per node (nullptr = unknown)

int findMode(Mode m) {
    for (int i = 0; i < kNumModes; i++) if (gModes[i].mode == m) return i;
    return -1;
}

void writeNode(DirectNode& n, const char* v) {
    int fd = open(n.path, O_WRONLY | O_CLOEXEC);
    if (fd < 0) {
        if (!n.optional && !n.warned) PLOG(WARNING) << "open " << n.path;
        n.warned = true;
        return;
    }
    ssize_t len = (ssize_t)strlen(v);
    if (write(fd, v, len) != len && !n.warned) {
        PLOG(WARNING) << "write " << n.path << " <- " << v;
        n.warned = true;
    }
    close(fd);
}

// Highest-priority active mode that sets the node wins; with none active the node returns to default.
void applyDirectLocked() {
    for (int ni = 0; ni < kNumNodes; ni++) {
        const char* want = gNodes[ni].def;
        int best = -1;
        for (int mi = 0; mi < kNumModes; mi++) {
            if (!gActive[mi] || gModes[mi].priority <= best) continue;
            for (int k = 0; k < gModes[mi].writeLen; k++) {
                if (gModes[mi].writes[k].node == ni) { want = gModes[mi].writes[k].value; best = gModes[mi].priority; }
            }
        }
        const bool set = best >= 0;
        if (!set && !gApplied[ni]) continue;                              // never touched: leave alone
        if (set && gApplied[ni] && strcmp(gApplied[ni], want) == 0) continue;
        writeNode(gNodes[ni], want);
        gApplied[ni] = set ? want : nullptr;                              // nullptr = back to default
    }
}

void acquireLocked(int mi) {
    const ModeDef& d = gModes[mi];
    if (gHandle[mi] > 0) { release_request(gHandle[mi]); gHandle[mi] = 0; }
    if (d.lockLen == 0) return;
    int h = interaction_with_handle(0, 0, d.lockLen, const_cast<int*>(d.lock));  // duration 0 = until released
    if (h <= 0) LOG(ERROR) << d.name << ": perf lock failed";
    else gHandle[mi] = h;
}

void releaseLocked(int mi) {
    if (gHandle[mi] > 0) { release_request(gHandle[mi]); gHandle[mi] = 0; }
}

bool isMasked(Mode m) {
    for (int mi = 0; mi < kNumModes; mi++) {
        if (!gActive[mi]) continue;
        for (int k = 0; k < gModes[mi].maskLen; k++) if (gModes[mi].masks[k] == m) return true;
    }
    return false;
}

bool isBoostMasked(Boost b) {
    for (int mi = 0; mi < kNumModes; mi++) {
        if (!gActive[mi]) continue;
        for (int k = 0; k < gModes[mi].boostMaskLen; k++) if (gModes[mi].boostMasks[k] == b) return true;
    }
    return false;
}

}  // namespace

bool isDeviceSpecificModeSupported(Mode type, bool* _aidl_return) {
    if (findMode(type) < 0) return false;   // not ours: let the HAL decide
    *_aidl_return = true;
    return true;
}

bool setDeviceSpecificMode(Mode type, bool enabled) {
    std::lock_guard<std::mutex> g(gLock);
    int mi = findMode(type);
    if (mi < 0) {
        // Only swallow enable=true of a masked mode; disable must reach the HAL so it can drop its own lock.
        return enabled && isMasked(type);
    }
    if (gActive[mi] == enabled) return true;   // duplicate
    gActive[mi] = enabled;
    LOG(INFO) << gModes[mi].name << (enabled ? " on" : " off");
    if (enabled) acquireLocked(mi); else releaseLocked(mi);
    applyDirectLocked();
    return true;
}

// Boost hooks. Not ours to advertise: the HAL decides support.
bool isDeviceSpecificBoostSupported(Boost, bool*) { return false; }

bool setDeviceSpecificBoost(Boost type, int32_t) {
    std::lock_guard<std::mutex> g(gLock);
    return isBoostMasked(type);   // swallow while a mode that masks it is active
}

}  // namespace aidl::android::hardware::power::impl
