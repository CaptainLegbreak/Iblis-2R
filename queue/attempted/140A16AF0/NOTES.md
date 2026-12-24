
## 2r-l40k (claude), 2026-12-24 03:45:08Z

# 0x140A16AF0 (2r-l40k): run a source, then append pending values

best.cpp (284 vs 334 bytes): a member function returning an 8-byte status by hidden pointer; 0x140A19910 is a member
of the object at +0x298 returning the same status. On success it calls 0x140A16C60(&values, values.size) and then
push_backs each pending value (+0x2C0) into the value array (+0x270) with the alias-safe push_back (index of the
value's address in the buffer taken before a grow). The original keeps more registers alive (saves rbp, rsi, rdi,
r12, r13 and r15, and r15 is never used), addresses everything from `this`, and reloads data and capacity per element;
ours hoists them. Probably a different container shape (an append/insert template, or a lambda). asmclimb made no
real progress.
