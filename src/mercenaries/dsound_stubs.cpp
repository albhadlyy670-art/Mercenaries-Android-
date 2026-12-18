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
X86_FUNC(sub_0029E64C) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E67D) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E682) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E687) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029E68C) { (void)base; Ok(ctx, 5); }
X86_FUNC(sub_0029F4BA) { (void)base; Ok(ctx, 2); }
X86_FUNC(sub_0029EE50) { (void)base; Ok(ctx, 2); }

// IDirectSound_CreateSoundStream(this, desc, &stream, outer): the title's audio engine creates its streams through
// the device, and the library's own version builds a voice on the console's hardware. DirectSoundCreateStream has a
// host version, which makes the stream the host keeps
X86_FUNC(sub_0029FC06) {
    (void)base;
    kernel::Args a{ctx};
    uint32_t r = kernel::CallGuest(ctx, 0x29FE37, {a[1], a[2]});
    kernel::Return(ctx, r, 4);
}
