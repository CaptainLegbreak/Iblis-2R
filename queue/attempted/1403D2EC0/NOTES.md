
## 2r-mkh0 (esk), 2026-12-19 21:50:22

Full primary Quests/a1q6.cpp593..620 SetPrimaryGoalDone callback, exact42AF30 binding; all external dependencies known and opaque. Modern Quest object embeds three 32GUID+ushortcount records20/A4/128, next310, source GETQUEST loop. Retail flag assertion retained.
Four bounded source probes: plain AddGUID actualLOCALCALL gives289normalized; full genuine forceinline AddGUID restores412. Actual QuestRecord.cpp18 -> BitManip.cpp138 mask-table helper layering restores428/native429 and native two TEST byte branches (flatshift source merged flags). Unsigned nullable GUID representation helper from exact37EA50 inert428, not a solution. Full actual source uses initialized positive bounded32 list/count and duplicate scan.
Obj comparison: not isolated1byte. Source gameRDI/unitRBX/flagsRSI vs native gameRSI/unitRDI/flagsR14; nullableGUID branch/default phase and second-list count cache differ. Native second append uses adjusted record pointer R10 and reloadcount; source uses root-relative count reuse. No barriers/qualifiers/dummy uses, no artificial aliasing. Preserve source/notes for a future genuinelynew boundary; do not replay count/RA grammar.

## 2r-l41k (claude), 2026-12-31 02:21:44Z

2r-l41k, Dec 31: the logic is equal, the registers are not. The original leaves rbx unused (rsi, rdi, r14) and adds to the second
GUID list through its own pointer (r10) with the count read again, while lists one and three go through the quest pointer.
Tried: four forms of the add helper, inline and __forceinline, the id as a local, inline and per call, the three list pointers as locals,
and 45 seconds of the walker (best stays 31).
