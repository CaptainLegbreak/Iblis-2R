# 14060B450 (g173, 451 bytes)

std::vector<T>::emplace(where, value&&) with reallocation inlined; element
size 0x6b0, allocator alignment 0x10. Same shape as matched 14070A790
(queue/matched/14070A790/candidate.cpp, vector emplace 0x290 default value);
source work/14060B450/candidate.cpp built from it. Callees: element move/ctor
sub_1405A2830 (rcx=dest, rdx=pValue), at-end copy helper sub_14060BAC0 (2 args
rcx=dest, rdx=src), reserve sub_14060B1A0(this, pNew, nNewSize, nNewCap),
length-error throw sub_1401B4B70 (int3), allocator sub_1406DC3E0 with
[rcx+8] vtable call (the allocate idiom
`auto allocate = (*(void*(***)(...))allocator)[1]` reproduces the call bytes).

Exact difference: ours 435 vs original 451. Register allocation differs
in one place: the original keeps nNewSize in r13 and spills pNewRecord to
[rsp+0x50]; ours puts pNewRecord in r13, spills nOldSize to [rsp+0x50] and
recomputes nNewSize as [rsp+0x50]+1 at the reserve call (the 16-17 byte gap),
and the magic constant lands in r10 (original r8) because pValue stays in r8
until after movabs; this is saved to r15 instead of r12. Everything else
(loops, nop padding, throw arm) matches.

Variants tried: free function vs Owner method (415/417), allocator pTable
idiom vs direct vtable cast, const vs non-const pValue, no pNewRecord local,
placement-new-style helpers, register/name changes: same gap. The matched twin
14070A790 has no third (value) parameter, which is the likely cause of the
spill choice; a source form that makes MSVC keep nNewSize in r13 and spill
pNewRecord was not found.
