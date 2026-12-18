// the sound chip's registers at 0xFE800000: the game's audio code (XACT in the xbe, and the XDK's timing) reads the
// chip's sample counter at 0xFE80200C directly, and there is no chip. a page of memory stands in, with the counter
// stepped at 48 kHz from the host clock by a small thread
#include <sys/mman.h>

#include <atomic>
#include <chrono>
#include <thread>

#include "core/log.h"
#include "kernel/kernel.h"

namespace mercenaries {

namespace {
constexpr uint32_t kApuBase = 0xFE800000;
constexpr size_t kApuSize = 0x80000;
constexpr uint32_t kSampleCounter = 0xFE80200C;
constexpr uint64_t kSampleRate = 48000;
}  // namespace

// the DSOUND library's 3D math function pointers (0x2BB0C4...), which DirectSoundUseFullHRTF fills in 0x2A0987 and the
// console's own DirectSoundCreate would; the host's DirectSoundCreate does neither, so a 3D voice update called through
// the first one jumped to 0. the same writes as 0x2A0987
static void InitDsoundTables() {
    kernel::W32(0x002BB0C4, 0x002A0253);
    kernel::W32(0x002BB0C8, 0x002A029C);
    kernel::W32(0x002BB0CC, 0x002A03FF);
    kernel::W32(0x002BB0D0, 0x002A0495);
    kernel::W32(0x002BB0D4, 0x002A04E0);
    kernel::W32(0x002BB0D8, 0x002A05F1);
    kernel::W32(0x002BB0DC, 0x002A0681);
    kernel::W32(0x002BB0E0, 0x002A0750);
    kernel::W32(0x002BB0E4, 0x002A07F2);
    kernel::W32(0x002BB0E8, 0x002A086B);
    kernel::W32(0x002BB0EC, 0x00000003);
}

void MapApu() {
    InitDsoundTables();
    static std::atomic<bool> done{false};
    if (done.exchange(true)) return;
    void* p = mmap(kernel::g_base + kApuBase, kApuSize, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    if (p == MAP_FAILED) {
        LOGE("apu: could not map the register page");
        return;
    }
    std::thread([] {
        using clock = std::chrono::steady_clock;
        const auto start = clock::now();
        for (;;) {
            uint64_t ns = uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(clock::now() - start).count());
            kernel::W32(kSampleCounter, uint32_t(ns * kSampleRate / 1000000000ull));
            std::this_thread::sleep_for(std::chrono::microseconds(500));
        }
    }).detach();
    LOGI("apu: register page mapped, sample counter running");
}

}  // namespace mercenaries
