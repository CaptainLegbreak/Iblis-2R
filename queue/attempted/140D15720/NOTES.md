
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:46:49

# Notes

Make, id + an array {pData; nSize; nCapacity with top bit = storage not owned}. Owned: take over and clear the source (keeps its flag bit). Not owned: allocate nSize*8 from sub_0000000140BB4BD0()->Alloc(.., 0x10) and copy the qwords.
candidate.cpp (byte-offset end pointer gives retail's shl/sar) is ~3 bytes long with several register/shape diffs:
- retail hoists the zero (xor r8d,r8d) above the first vptr store and keeps the event in rsi (push rsi);
- retail allocator call is mov rcx,[rax]; mov r9,[rcx+8]; mov rcx,rax; call r9 (explicit function pointer load);
- retail re-reads pTo->pData after storing it and copies with the sub rcx,rbx / [rcx+rbx] loop form.
Probably written as separate inline helpers (reserve, then append range); not found.
