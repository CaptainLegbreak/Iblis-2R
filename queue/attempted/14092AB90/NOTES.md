
## 2r-lym7 (claude), 2026-12-12 23:14:53

# 0x000000014092AB90
Settings constructor: six float defaults, copies a 16-byte range to +0x18, calls sub_0000000140F14BA0(this), returns this.
The original returns `mov rax, rcx` right after the call, so it relies on the callee leaving rcx untouched.
Only LTCG knows that about a callee; a plain compile keeps `this` in rbx (push/pop, 6 bytes more).
Everything else in candidate.cpp lines up. Should match with a /GL build mode.
