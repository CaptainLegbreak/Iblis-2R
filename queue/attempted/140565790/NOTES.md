
## 2r-cl07 (claude), 2026-12-22 09:48:26Z

# 0x140565790
Queues a "unit added" event: {kind 0, unit->+0xD8, unit, unit->type, unit->id, 0x60-byte transform} appended to
the list at this+0x1010 with 0x14057BDF0. The transform comes from 0x140565530, a member of the same object that
returns by value (rcx = this, rdx = return slot, r8 = unit; rcx is not reloaded).
candidate.cpp (getter as a member returning by value) has every instruction; left: the image puts
`lea rdx, [rsp+0xA0]` before the event stores and copies the transform with loads two ahead of the stores, ours
one ahead (53 bytes). Tried: aggregate init of the event (in-place construction, 125 bytes), rows as 6 x Vec4,
a transform local (212).
