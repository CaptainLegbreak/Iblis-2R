
## 2r-8hy5 (claude), 2026-12-14 02:43:13

# 0x140F71310 — destructor body dropping a refcounted member

Logic matched: own vtable 0x1417B16F8, sub_1407E9A20(this+0x60), drop the reference at 0x50 (Destroy(0), then the
free hook g_141DE7278 or sub_1407E3030), base vtable 0x1417560E8, tail call sub_1407ECCF0(this+0x18).
Only the rbx save slot differs ([rsp+0x10] in the original, [rsp+8] here): the open home-slot family
(docs/MATCHING_LESSONS.md, "Destructor bodies that drop a refcounted member").
