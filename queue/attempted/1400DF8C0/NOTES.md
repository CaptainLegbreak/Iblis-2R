
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:27:25Z

# 0x1400DF8C0 (lane 2, chat 2r-s48u)
candidate.cpp: out-params scoped in an inner block gives back the tail jumps to 0x1400DF040.
Left: image frame is sub rsp,0x30, ours 0x20 (extra 0x10 the image never touches; out-params sit in home slots in both).
Looks like a local removed after LTCG inlining. With the frame off by 0x10 the PGO layout pass can't place the
type-2 block (call DF760; jmp common tail), so match.py reports the DF760 call at +0xc6 as mis-mapped.
Released: frame-size-only pattern, not worth more time now.
