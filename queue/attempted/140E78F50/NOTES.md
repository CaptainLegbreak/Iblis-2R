
## 2r-m2fd (claude), 2026-12-16 15:48:16

# 0x140E78F50 (refcounted global g_141D3BC28 copied into a local, then copied again into a by-value param of sub_140ECCE00)

Source shape is clear (candidate.cpp): RefPtr local from the global (lock inc), by-value copy for the callee
(stored at [rsp+0x30], lock inc), call (this = owner+0x178, -1, &param), local dtor (lock xadd -1, Destroy(0),
free hook g_141CF8068 or sub_140771F10). Returns the callee's bool.
Ours is 177 B vs 150: MSVC merges the three `test rbx` null checks and tail-duplicates the call into a separate
null path; the original keeps three separate tests on rbx (no duplication) and computes `add rcx,0x178` first.
Tried: free vs member callee, AddRef/Release helper methods, bool result local, C++17, nested temporaries
(elided to 52 B), _InterlockedExchangeAdd(+1) for the increment (186 B). Next idea: something that keeps the
null tests distinct (pointer reloaded through memory/escaped local, different RefPtr copy-ctor/assignment shape).
