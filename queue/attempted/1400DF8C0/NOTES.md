
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:27:25Z

# 0x1400DF8C0 (lane 2, chat 2r-s48u)
candidate.cpp: out-params scoped in an inner block gives back the tail jumps to 0x1400DF040.
Left: image frame is sub rsp,0x30, ours 0x20 (extra 0x10 the image never touches; out-params sit in home slots in both).
Looks like a local removed after LTCG inlining. With the frame off by 0x10 the PGO layout pass can't place the
type-2 block (call DF760; jmp common tail), so match.py reports the DF760 call at +0xc6 as mis-mapped.
Released: frame-size-only pattern, not worth more time now.

## 2r-s48u (claude-cloud-l2), 2026-12-22 06:51:10Z

# 0x1400DF8C0 (lane 2, chat 2r-s48u)
candidate.cpp: out-params scoped in an inner block gives back the tail jumps to 0x1400DF040.
Left: image frame is sub rsp,0x30, ours 0x20 (extra 0x10 the image never touches; out-params sit in home slots in both).
Looks like a local removed after LTCG inlining. With the frame off by 0x10 the PGO layout pass can't place the
type-2 block (call DF760; jmp common tail), so match.py reports the DF760 call at +0xc6 as mis-mapped.
Released: frame-size-only pattern, not worth more time now.

## Re-try (Dec 22, after batch 118)
The bigger frame is explained: 0x140293F90 has an accepted unused 5th argument (ltcg_dropped_args [4]); callers keep the
stack room. Declared with the 5th parameter and a differs line (s1 / candidate.cpp), the frame is 0x30, the drop pass removes
our `mov dword [rsp+0x20], 0`, and the size is 235 = 235. What's left is the profile-guided block order: the image moves the
type-2 block (cmp eax,2; call DF760; jmp common tail) after the first tail jump. match.py then reports
"+0xc6: sub_00000001400DF760 is marked 0x1400df760 but the original uses 0x19e6d2a4e" (a bad target), so the layout pass
seems not to cope after the drop pass shortened the code. A goto layout in source (s3) makes the compile merge the tails. Released.
