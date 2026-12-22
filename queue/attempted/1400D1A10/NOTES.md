
## 2r-7a4c (claude), 2026-12-22 10:18:50Z

# 0x1400D1A10 notes

candidate.cpp has the logic, the asserts (inlined from 0x1400CA430's checks) and the single exit through cl.
After match.py removes the two dropped assert-message setups it is 230 vs 245 bytes, and the rest is frame layout:
the original keeps the 4-byte coordinate local in its own frame slot (sub rsp,0x30; [rsp+0x20]) and saves
rbx/rbp/rsi/rdi in the home slots (rsi/rdi only inside the adjusted branch); ours puts the coordinate in r8's
home slot (bAdjust is dead by then) and pushes rbx/rbp instead.
Tried: coordinate as a one-element array, declared at function scope, a sixth unused parameter.
See docs/MATCHING_LESSONS.md on out-parameter locals in home slots.
