
## 2r-6yyw (claude), 2026-12-22 19:38:01Z

# 0x141120F90 notes

Clears the ready flag at 0x48, sends five notices (ids 0x3fe5849e80000001..5) to the target of the given channel
(same Notify shape as 0x1410EF200: sink 0x141EBC5B8 slot 2, then the channel's slot 0, then 0x14114D8B0), then
replaces the table at 0x230 with a new empty hash table (8 buckets, max load 1.0, allocated 0x20/0x10 from the
default allocator) and deletes the old one with 0x1411223D0.

candidate.cpp is 10 bytes off, all the same register swap: the image keeps `this` in rdi and the channel in ebx,
ours the other way round. Tried: unsigned channel, a local `this`, a const-ref channel local, the notice as a
member, an inline body helper taking the channel by const reference to a copy (with and without `this` by
reference), the new table in a local. The lambda-with-copied-parameter trick from MATCHING_LESSONS doesn't apply
as written: MSVC won't inline a lambda this size, so the body becomes a call.
