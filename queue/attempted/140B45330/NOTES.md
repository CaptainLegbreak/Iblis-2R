
## 2r-7a4c (claude), 2026-12-22 18:59:39Z

# 0x140B45330 notes

Job queue push: a closed queue (+0xD8, read as an atomic bool: movzx/test) fails the request with
0x140B44150(request, g_14165C8CC). Otherwise allocates a 0x58-byte job through the registry hook
(0x140B2F040()->+8, size 0x58, align 8, file "" g_1415F6C40), fills {queue+8, queue, request, request+0x18 id,
name string (allocator|1, 23-char inline buffer, room byte 0x17, assigned with 0x140BCF210(str, 0, text, strlen)),
0, false, null, state 2}, appends it to the job array at +0x50 under the SRW lock at +0x18 (grow with 0x140B1BA90),
and wakes the worker 0x140B5A2F0.

best.cpp has the logic and block order; left: cl keeps `this` in rbx and the name in rdi (original the other way),
builds the name string off rsi instead of a rcx base, and saves r14 for no use. Tried: free function and member,
inline IsClosed, atomic flag, a string constructor with placement new. Callees 0x140B44150, 0x140BCF210 are open.
