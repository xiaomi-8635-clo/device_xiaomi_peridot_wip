#define LOG_TAG "qtipower-ext-peridot"

#include <aidl/android/hardware/power/Boost.h>
#include <aidl/android/hardware/power/Mode.h>
#include <android-base/logging.h>
#include <fcntl.h>
#include <unistd.h>

#include <array>
#include <cstring>
#include <mutex>

#include "utils.h"

namespace aidl::android::hardware::power::impl {
namespace {

struct DirectNode { const char* path; const char* def; bool optional; bool warned; };
struct DirectWrite { int node; const char* value; };
struct ModeDef {
    Mode mode; const char* name; int priority;
    const int* lock; int lockLen;
    const DirectWrite* writes; int writeLen;
    const Mode* masks; int maskLen;
    const Boost* boostMasks; int boostMaskLen;
};

DirectNode gNodes[] = {
    {"/dev/cpuset/hal-display/cpus", "0-2", false, false},                                             // CpusetHalDisplay
    {"/sys/devices/system/cpu/bus_dcvs/DDR/24091000.qcom,bwmon-ddr/hyst_length", "4", false, false},    // DdrBwHystLength
    {"/sys/devices/system/cpu/bus_dcvs/LLCC/240b7400.qcom,bwmon-llcc/hyst_length", "4", false, false}, // LlccBwHystLength
    {"/proc/sys/walt/sched_group_downmigrate", "85", false, false},                                     // SchedGroupDown
    {"/proc/sys/walt/sched_util_busy_hyst_cpu_ns", "0 0 0 0 0 0 0 0", false, false},                    // WaltBusyHystCpuNs
    {"/proc/sys/walt/sched_downmigrate", "65 85", true, false},                                         // WaltSchedDownmigrate
    {"/proc/sys/walt/sched_upmigrate", "71 95", true, false},                                          // WaltSchedUpmigrate
};
constexpr int kNumNodes = 7;

constexpr int kGAMELock[] = {
    0x4280C000, 353,      // GPUMinFreq (prevent bottom-OPP dips between frames)
    0x4282C000, 80,       // GPUIdleTimer (prevent premature rail collapse between frames)
    0x40CAC000, 40,       // UclampTAMin (40% capacity floor for top-app responsiveness)
    0x4143C000, 2361600,  // Cpu3WaltHispeedFreq (policy3 BIG efficiency cliff: 466mW vs 647mW at 2572MHz)
    0x41440000, 85,       // Cpu3WaltHispeedLoad (BIG cluster = 000)
    0x4143C200, 2457600,  // Cpu7WaltHispeedFreq (policy7 PRIME efficiency cliff: 1082mW vs 1515mW at 2668MHz)
    0x41440200, 85,       // Cpu7WaltHispeedLoad (PRIME cluster = 200)
    0x41448200, 8000,     // Cpu7WaltDownRateLimitUs
    0x40CE8000, 1,      // UclampTALatency
    0x43020000, 40,     // DdrBwIoPercent
    0x41834000, 40,     // LlccBwIoPercent
    0x43C0C000, 0,      // WaltSchedIdleEnough
    0x40C7C000, 35,     // SchedMinTaskUtilForBoost
    0x40C78000, 25,     // SchedMinTaskUtilForColoc
    0x40CFC000, 35,     // SchedMinTaskUtilForUclamp
    0x43034000, 4,      // DdrBwSampleMs
    0x4183C000, 4,      // LlccBwSampleMs
    0x43C18000, 2,      // WaltSchedHeavyNr
};
constexpr DirectWrite kGAMEWrites[] = {
    {0, "0-6"},                                                             // CpusetHalDisplay
    {1, "10"},                                                              // DdrBwHystLength
    {2, "10"},                                                              // LlccBwHystLength
    {3, "35"},                                                              // SchedGroupDown
    {4, "5000000 5000000 5000000 5000000 5000000 5000000 5000000 4000000"}, // WaltBusyHystCpuNs
    {5, "45 60"},                                                           // WaltSchedDownmigrate
    {6, "65 85"},                                                           // WaltSchedUpmigrate
};
constexpr Mode kGAMEMasks[] = {Mode::LAUNCH};
constexpr Boost kGAMEBoostMasks[] = {Boost::INTERACTION};

ModeDef gModes[] = {
    {Mode::GAME, "GAME", 20,
     kGAMELock, (int)(sizeof(kGAMELock) / sizeof(int)),
     kGAMEWrites, (int)(sizeof(kGAMEWrites) / sizeof(DirectWrite)),
     kGAMEMasks, (int)(sizeof(kGAMEMasks) / sizeof(Mode)),
     kGAMEBoostMasks, (int)(sizeof(kGAMEBoostMasks) / sizeof(Boost))},
};
constexpr int kNumModes = (int)(sizeof(gModes) / sizeof(gModes[0]));

std::mutex gLock;
std::array<bool, kNumModes> gActive{};
std::array<int, kNumModes> gHandle{};
std::array<const char*, kNumNodes + 1> gApplied{};
bool gDisplayInactive = false;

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

void applyDirectLocked() {
    for (int ni = 0; ni < kNumNodes; ni++) {
        const char* want = gNodes[ni].def;
        int best = -1;
        if (!gDisplayInactive) {
            for (int mi = 0; mi < kNumModes; mi++) {
                if (!gActive[mi] || gModes[mi].priority <= best) continue;
                for (int k = 0; k < gModes[mi].writeLen; k++) {
                    if (gModes[mi].writes[k].node == ni) { want = gModes[mi].writes[k].value; best = gModes[mi].priority; }
                }
            }
        }
        const bool set = best >= 0;
        if (!set && !gApplied[ni]) continue;
        if (set && gApplied[ni] && strcmp(gApplied[ni], want) == 0) continue;
        writeNode(gNodes[ni], want);
        gApplied[ni] = set ? want : nullptr;
    }
}

void acquireLocked(int mi) {
    const ModeDef& d = gModes[mi];
    if (gHandle[mi] > 0) { release_request(gHandle[mi]); gHandle[mi] = 0; }
    if (d.lockLen == 0) return;
    int h = interaction_with_handle(0, 0, d.lockLen, const_cast<int*>(d.lock));
    if (h <= 0) LOG(ERROR) << d.name << ": perf lock failed";
    else gHandle[mi] = h;
}

void releaseLocked(int mi) {
    if (gHandle[mi] > 0) { release_request(gHandle[mi]); gHandle[mi] = 0; }
}

bool isMasked(Mode m) {
    if (gDisplayInactive) return false;
    for (int mi = 0; mi < kNumModes; mi++) {
        if (!gActive[mi]) continue;
        for (int k = 0; k < gModes[mi].maskLen; k++) if (gModes[mi].masks[k] == m) return true;
    }
    return false;
}

bool isBoostMasked(Boost b) {
    if (gDisplayInactive) return false;
    for (int mi = 0; mi < kNumModes; mi++) {
        if (!gActive[mi]) continue;
        for (int k = 0; k < gModes[mi].boostMaskLen; k++) if (gModes[mi].boostMasks[k] == b) return true;
    }
    return false;
}

}  // namespace

bool isDeviceSpecificModeSupported(Mode type, bool* _aidl_return) {
    if (findMode(type) < 0) return false;
    *_aidl_return = true;
    return true;
}

bool setDeviceSpecificMode(Mode type, bool enabled) {
    std::lock_guard<std::mutex> g(gLock);
    if (type == Mode::DISPLAY_INACTIVE) {
        if (gDisplayInactive != enabled) {
            gDisplayInactive = enabled;
            LOG(INFO) << "DISPLAY_INACTIVE " << (enabled ? "on (suspending modes)" : "off (restoring modes)");
            for (int i = 0; i < kNumModes; i++) {
                if (!gActive[i]) continue;
                if (enabled) releaseLocked(i);
                else acquireLocked(i);
            }
            applyDirectLocked();
        }
        return false;
    }
    int mi = findMode(type);
    if (mi < 0) {
        return enabled && isMasked(type);
    }
    if (gActive[mi] == enabled) return true;
    gActive[mi] = enabled;
    LOG(INFO) << gModes[mi].name << (enabled ? " on" : " off");
    if (enabled) {
        if (!gDisplayInactive) acquireLocked(mi);
    } else {
        releaseLocked(mi);
    }
    applyDirectLocked();
    return true;
}

bool isDeviceSpecificBoostSupported(Boost, bool*) { return false; }

bool setDeviceSpecificBoost(Boost type, int32_t) {
    std::lock_guard<std::mutex> g(gLock);
    return isBoostMasked(type);
}

}  // namespace aidl::android::hardware::power::impl
