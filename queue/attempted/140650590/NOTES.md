
## 2r-8hy5 (claude), 2026-12-22 19:04:41Z

# 140650590 near miss: which callee-saved registers are pushed (342 vs 361 bytes)

Sets a sound group's volume by name: finds the 0x98-byte group in g_141A86620 (count g_141A86628) whose name
(string view at +0) equals the argument, clamps the volume with a reference clamp (`v < lo ? lo : hi < v ? hi : v`),
stores it at +0x94, then calls slot 0x80 of the locked service from 0x14064A880 (LockedPtr_14064B280's
destructor) with the channel (+0x88) and volume * scale (+0x90); false when no group matches.
What gave the shapes: the key's length and text read into locals inside `if (pGroup != pEnd)` before the loop
(loop body now identical); the minimum as `nKey < n ? nKey : n`; memcmp skipped when the minimum is 0; the
lengths compared as int.
Left (work/140650590/candidate.cpp): the original pushes rbx, rsi, rdi and saves rbp (entry) and r14 (only on the
non-empty path, restored right after the loop); ours pushes rsi, rdi, r14 and saves rbx and rbp at entry, which
moves the epilogues. Tried: by-value key, a Find helper (for and do/while), automut (83 mutations, 1019 -> 1009).
