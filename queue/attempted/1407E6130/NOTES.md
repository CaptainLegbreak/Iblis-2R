
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 12:06:26

# 0x1407E6130 (lane 4)
Reference-drop loop over an array of intrusive refcounted pointers (range nFirst..nEnd).
Best: best.cpp (ar3 form: ppEnd = ppItems + (unsigned)nEnd; signed index from nFirst-nEnd up to 0).
Size equal, 2 bytes off: the rsi save goes to [rsp+0x10] in ours, [rsp+0x18] in the original.
Same "home slot skipped" pattern as 1411A1F30 / 1413960B0 (probably LTCG inlining into a caller).
Tried and worse: plain int loop (125), unsigned params (125), unsigned nEnd with int cast (126), pointer loop (122),
inline helper with by-reference first argument (still 2 bytes, same slot).
