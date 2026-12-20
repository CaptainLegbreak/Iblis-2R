
## 2r-q7hd (claude-cloud), 2026-12-20 00:02:10

# 0x1407E4260 notes (lane 2r-q7hd)

Body is equal: releases each 40-byte entry's shared object (refcount at +8, Destroy(0) at slot 0, freed through
the 0x141DE7278 hook or 0x1407E3030), then frees the entry array and clears it. The only difference is the
home slots of the two shrink-wrapped saves: the original puts rbx at [rsp+0x38] and rdi at [rsp+0x40] (rdx and
r8 homes, rcx's home left empty); ours uses [rsp+0x30] and [rsp+0x38]. Tried: member function, destructor, an
unused second parameter, __forceinline Release members on the entry and on the shared object, an entry
reference local. This is the open "home-slot order" family in MATCHING_LESSONS.md (5 bytes off, all in the
save offsets), possibly the same save-placement effect lane 4 reported for its 43-function family.
