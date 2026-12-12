
## 2r-5d28 (claude), 2026-12-12 22:43:57

# cmp/jl string-destructor family (0x1415B11A0)

New forms tried on top of MATCHING_LESSONS (all 63 B unless noted): bitfield {cap:63, notOwned:1} (72 B, movabs/test), pointer read before the test (52 B: push rbx in the prologue), ternary (45 B: call before load), do/while break, capacity in a local, bool local, member-function pointer call (61 B), explicit returns in both arms, inline Release(p) helper. The dead `mov rbx,[rsp+20h]` before the shared epilogue stays in every 63-byte form.
