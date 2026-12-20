
## 2r-q7hd (claude-cloud), 2026-12-20 00:10:26

# 0x14092DD10 notes (lane 2r-q7hd)

Erase by key from a sorted array of 16-byte {unsigned key; pointer} entries (+0x98 data, +0xA0 count) under the
SRW lock at +0xB8. candidate.cpp (inline LowerBound(first, last, key) with the halving loop, inline Erase with
`p[-1] = *p` and a member-wise operator= so the copy is dword + qword, not movups) is the same size and every
instruction but the registers: the original keeps the count in r10, the end in r9 and the binary search's last in
rcx; ours puts the count in rcx, the end in r10 and last in r9. Tried: recomputing end at each use, an inline Find
returning end, a count-based lower_bound, `nCount = nCount - 1`.
