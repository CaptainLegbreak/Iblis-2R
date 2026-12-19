
## 2r-s48u (claude-cloud-l2), 2026-12-19 21:26:22

# 0x140EEA890
One-time visit: if state+0xE0 is 0, a visitor {vtable 1417AE558, &state+0xD8} is passed to the shared object g_141E2AED8 (slot 6) under
a held reference (inc, then the 1415BA440-style release with a local copy), then xchg 1 into +0xE0 and, if the bool, 140EE9AD0(state).
Same length, 4 bytes: the open home-slot family again (original saves rsi in [rsp+0x18], rbx in [rsp+0x48]; ours one slot lower).
C++17 does not change it. Like 140F70C60 and 1407EA5F0, the function destroys an object with a destructor around a call.
