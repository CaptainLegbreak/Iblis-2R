
## 2r-8hy5 (claude), 2026-12-14 13:15:23

140F740B0: destructor: sets its vtable (0x1417B1880), drops the shared object at +0x80 (xadd -1; on 1 virtual dtor
with flag 0, then the free hook g_141DE7278 or sub_1407E3030), destroys the members at +0x68 and +0x58 with
sub_1407E9A20, sets the base vtable 0x1417560E8 and tail-calls sub_1407ECCF0 on +0x18 (same family as 140F969B0).
With _ReadWriteBarrier after the vtable store, only the rbx save slot differs ([rsp+0x10] vs ours [rsp+8]);
an unused second parameter does not move it. Open home-slot family (docs/MATCHING_LESSONS.md around line 1315).
