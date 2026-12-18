// a native crash leaves a trace in the log: the signal, the fault address, the registers and the call stack as
// libmain.so offsets (CI publishes libmain.symbols.txt to turn them into the recompiled functions' names)
#include <dlfcn.h>
#include <signal.h>
#include <unistd.h>
#include <unwind.h>
#include <ucontext.h>

#include <cstdint>
#include <cstring>

#include "core/log.h"

namespace {

struct Trace {
    int n = 0;
};

_Unwind_Reason_Code Frame(_Unwind_Context* c, void* arg) {
    Trace& t = *static_cast<Trace*>(arg);
    uintptr_t pc = _Unwind_GetIP(c);
    if (!pc) return _URC_END_OF_STACK;
    Dl_info info{};
    if (dladdr(reinterpret_cast<void*>(pc), &info) && info.dli_fbase) {
        const char* file = info.dli_fname ? std::strrchr(info.dli_fname, '/') : nullptr;
        LOGE("  #%d pc %08llx %s %s", t.n, (unsigned long long)(pc - uintptr_t(info.dli_fbase)),
             file ? file + 1 : "?", info.dli_sname ? info.dli_sname : "");
    } else {
        LOGE("  #%d pc %016llx", t.n, (unsigned long long)pc);
    }
    return ++t.n >= 40 ? _URC_END_OF_STACK : _URC_NO_REASON;
}

void Handler(int sig, siginfo_t* info, void* ucv) {
    auto* uc = static_cast<ucontext_t*>(ucv);
    LOGE("crash: signal %d code %d fault address %p, thread %d", sig, info->si_code, info->si_addr, int(gettid()));
#if defined(__aarch64__)
    const auto& m = uc->uc_mcontext;
    LOGE("  pc %016llx sp %016llx lr %016llx", (unsigned long long)m.pc, (unsigned long long)m.sp,
         (unsigned long long)m.regs[30]);
    for (int i = 0; i < 29; i += 4)
        LOGE("  x%-2d %016llx %016llx %016llx %016llx", i, (unsigned long long)m.regs[i],
             (unsigned long long)m.regs[i + 1], (unsigned long long)m.regs[i + 2], (unsigned long long)m.regs[i + 3]);
    Dl_info at{};
    if (dladdr(reinterpret_cast<void*>(m.pc), &at) && at.dli_fbase)
        LOGE("  fault in %s at offset %08llx", at.dli_fname ? at.dli_fname : "?",
             (unsigned long long)(m.pc - uintptr_t(at.dli_fbase)));
#endif
    Trace t;
    _Unwind_Backtrace(Frame, &t);
    signal(sig, SIG_DFL);  // the system's own report follows
    raise(sig);
}

__attribute__((constructor)) void Install() {
    static char stack[64 * 1024];
    stack_t ss{};
    ss.ss_sp = stack;
    ss.ss_size = sizeof stack;
    sigaltstack(&ss, nullptr);
    struct sigaction sa{};
    sa.sa_sigaction = Handler;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_RESETHAND;
    sigemptyset(&sa.sa_mask);
    for (int s : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT, SIGTRAP}) sigaction(s, &sa, nullptr);
}

}  // namespace
