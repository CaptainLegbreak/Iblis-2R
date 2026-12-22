
## 2r-7a4c (claude), 2026-12-22 07:40:51Z

# 14015EF90 — rebuild the installed instance (via 140161930) from text when an obfuscated setting is set

Status: with match.py's LTCG dropped-argument step, 3 bytes off (candidate.cpp). The only difference is
the register for the decoded setting: `(g_1419E95B8 ^ 0xE0A9CE9A68C4DDF4) + 0x2E146168FAE811E3` is
built in rdx in the original and in rax in ours.

Learned: 1400A26C0 fills an out text (pointer, length, capacity with the top bit = not owned, 0xA8 inline)
and returns that same pointer (the original reads `[rax]`). The text's destructor must run after the
140161930 call, so that call stays inside the text's scope. The else path passes a literal null.
Tried: the decoded value as a pointer local, a separate xor/add local, a const void* test, passing the
decoded pointer on the else path (that grows the frame to 0x100).
