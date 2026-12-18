// kernel exports the SDK runtime does not have but Mercenaries imports
#include "kernel/exports.h"

using namespace kernel;

// the APC routine of overlapped file i/o (ReadFileEx and the like): ApcContext is the title's completion routine, the
// io status block doubles as its OVERLAPPED. calls routine(error, bytes transferred, overlapped) on the thread
KERNEL_EXPORT(232, NtUserIoApcDispatcher, 3) {
    uint32_t routine = a[0], iosb = a[1];
    if (!routine) return 0;
    uint32_t status = R32(iosb), bytes = R32(iosb + 4);
    uint32_t error = status == 0 ? 0 : status == 0xC0000011u ? 38 /* ERROR_HANDLE_EOF */ : status & 0xFFFF;
    CallGuest(ctx, routine, {error, bytes, iosb});
    return 0;
}
