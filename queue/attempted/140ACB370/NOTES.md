
## 2r-7a4c (claude), 2026-12-22 18:59:39Z

# 0x140ACB370 notes

Job queue push: a closed queue (+0xD8, read as an atomic bool: movzx/test) fails the request with
0x140ACA190(request, g_14157AA9C). Otherwise allocates a 0x58-byte job through the registry hook
(0x140AB5FD0()->+8, size 0x58, align 8, file "" g_141568C30), fills {queue+8, queue, request, request+0x18 id,
name string (allocator|1, 23-char inline buffer, room byte 0x17, assigned with 0x140B54620(str, 0, text, strlen)),
0, false, null, state 2}, appends it to the job array at +0x50 under the SRW lock at +0x18 (grow with 0x140AA1BC0),
and wakes the worker 0x140AE0390.

best.cpp has the logic and block order; left: cl keeps `this` in rbx and the name in rdi (original the other way),
builds the name string off rsi instead of a rcx base, and saves r14 for no use. Tried: free function and member,
inline IsClosed, atomic flag, a string constructor with placement new. Callees 0x140ACA190, 0x140B54620 are open.
