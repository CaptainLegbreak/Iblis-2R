
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:43:32

# 0x140820600 (lane 3, 2r-djd1)

Sets TCP_NODELAY (IPPROTO_TCP 6, option 1) on the socket at +0x18 under the critical section at +0x248, skipped when
the socket is negative. The original stores the bool argument to its home slot, saves rdi without using it, and
passes a constant 1 (written into rcx's home slot) as the option value: LTCG propagated the bool (every caller
passes true) after the frame was laid out. A unit compile either keeps the bool in a register (`int nValue =
bNoDelay`, 104 bytes, candidate.cpp) or, with a constant, drops the spill and the rdi save. Same family as the
dropped-args cases; an owner-side entry for a constant-propagated arg would be needed.
