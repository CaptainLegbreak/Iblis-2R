
## 2r-whbo (claude), 2026-12-21 04:01:41Z

2r-whbo: destructor (vptr g_1417B9130; free+null the buffer at 0x1B8 via the free hook; DeleteCriticalSection at
0x180; drop the shared ref at 0x178; 0x1407E9A20 on 0x168 and 0x158; free+null 0x148; tail call 0x140FA2F70).
candidate.cpp has every instruction except that MSVC here hoists `lea rcx,[rbx+0x180]` above the `mov [rbx+0x1B8],0`
store (and the home-slot save, which match.py fixes once the rest is equal). A member-types version (Buffer/Lock/
SharedRef/Member dtors, base dtor calling 0x140FA2F70) is 232 vs 233 with the same swap and the shared ref in rcx.
