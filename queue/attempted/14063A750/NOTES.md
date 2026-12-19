
## 2r-5d28 (claude), 2026-12-19 22:31:23

# 0x14063A750: typed cast of a type-erased value (5 functions share this shape)

Siblings: 14063A670 (op 4), 14063A750 (op 5), 1406FA160 (op 5), 1408B9870 (op 4), 1408B9950 (op 5).
Logic: if the value has a type node, copy the target type info from the type accessor; if the node id equals it,
ask the manager (op 8) for its type info in a zeroed query and return op 4/5 when the id equals the type id;
otherwise look up the base link (sub_1405EDE80 / sub_140548C50) and tail-call its cast function at +0x18
with the manager's op 4/5 result.

Best: best.cpp here, 216 of 219 bytes. The query must be zeroed field by field like queue/matched/14053EDF0
(int, int, then a pair of pointers set to {}); that part now matches.
What is left: the original keeps the accessor's result in rcx (mov rcx, rax) and reads the key qword into rax,
then in the base branch copies the 24-byte type info from [rcx] with movups/movsd loads first and movups stores.
Ours keeps it in rax and copies with movaps. Tried: by-value prototype for the finder (differs line), inline
wrappers by value and by reference, a 64-bit key with Id() = key >> 32, one reused local with memcpy (loses the
tail call), a helper taking the type, node local, reversed compare. All stay at 216 bytes.
