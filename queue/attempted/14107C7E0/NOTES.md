
## 2r-8hy5 (claude), 2026-12-21 01:13:31

# 14107C7E0 notes (2r-8hy5)
Six-way switch (jump table, default returns): copy a 16-byte counted buffer {ptr, uint size} into slot i at
+8+16*i; if src ptr and src size are set: record size at +4 and set flag bit (1<<i) at +0, else clear it.
candidate.cpp is byte-equal except the set path in each case: the original stores the size (`mov [rcx+4],eax`)
before `or [rcx],bit`; MSVC here always emits the `or` first. Tried size-before/after-flag order, a size local, an
inline IsSet helper, bitfield flags, and a shared tail after the switch (no tail duplication: 168 bytes).
