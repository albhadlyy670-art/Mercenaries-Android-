// DirectSound exports Mercenaries' audio engine (XACT) calls that the host does not implement: left alone they run the
// console's voice code on the host's objects and fault (the voice hardware block is not there). each returns S_OK and
// pops its arguments, so the setting is ignored. the list is the xbe's linked .XTLID exports of the DSOUND section
// without a host version, with the voice wrappers XACT calls directly (pause, pitch, LFO, envelope and the like)
#include "xdk/hle.h"

namespace {
inline void Ok(X86Context& ctx, int args) { kernel::Return(ctx, 0, args); }
}  // namespace

X86_FUNC(sub_0029E489) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E4A5) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E4C1) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E5E9) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E605) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E621) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E642) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E647) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E665) { (void)base; Ok(ctx, 4); }
X86_FUNC(sub_0029E67D) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029EE50) { (void)base; Ok(ctx, 2); }
