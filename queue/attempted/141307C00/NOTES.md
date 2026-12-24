
## 2r-8hy5 (claude), 2026-12-22 03:12:07Z

# 0x141307C00 notes (2r-8hy5)

Logic is complete in candidate.cpp: owner at +8 must exist and be active (+0xB1); under the critical section at
+0x1C8, if the source (+0x1B8) exists and the owner is still active, call the callback (+0x28, tagged function object)
with (source->slot 0x30, source->slot 0x38) by reference (MSVC's right-to-left evaluation gives the original's call
order), then source->slot 0x40(source->slot 0x38()); leave and return true.
Ours is 201 bytes, the original 227: the original duplicates the LeaveCriticalSection/return tail (one copy restores
rdi, one does not). Both an explicit Enter/Leave and an RAII guard with an early return merge the tails.
Same family as the tail-duplicated call sites (0x140F462D0).
