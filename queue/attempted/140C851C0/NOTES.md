
## 2r-8hy5 (claude), 2026-12-22 13:33:38Z

# 140C851C0 near miss (373 vs 374 bytes)

Telemetry timing record: session elapsed time (or whole length once ended), the active session id, and the time
since the previous call, in ms, written into the message from sub_0000000140069830(sub_0000000140C84210() + 0x2848).
work/140C851C0/candidate.cpp has the full logic (best: struct wrapper around nNow, 64-bit session id local).

Remaining difference: the original puts the QueryPerformanceCounter out-local in its own frame (sub rsp,0x30,
[rsp+0x20]); ours puts it in rcx's home slot (sub rsp,0x20, [rsp+0x40]). This also shifts register choice in the
second inlined clock read (rcx vs r8). Tried: four parameters (three unused), the local declared in the caller and
passed by reference, an aligned local, a zero-initialised local (bigger), a 16-byte wrapper (breaks the code).
