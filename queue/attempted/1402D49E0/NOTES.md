
## 2r-5d28 (claude), 2026-12-20 01:27:46

# 0x1402D49E0

Packs a direction and a magnitude into 16 bits: atan2f(v[1], v[0]) wrapped to [-pi, pi], scaled by 1024/(2pi) and
clamped to [0, 1024] (10 bits); the magnitude clamped to [0, 1] times 31 (5 bits); then a bool flag (1 bit). The bits
go through an inlined bit writer (mask table g_000000014165AC38) into a 2-byte buffer that is returned as a word.

best.cpp has the right maths and front half (constants and clamp order match). The writer part is short: 575 vs 630
bytes. Differences seen:
- the original converts both values to 16 bits before writing (movzx r9d, r8w) yet shifts them as int (sar);
- the first 10-bit write is specialised on a branch "count < 8" with the byte mask preloaded, where ours uses cmov;
- the original keeps the current byte pointer in three registers and reads the byte before masking;
- the clamp temporary sits in the fourth home slot (rsp+0x88) and the buffer in the magnitude's home slot.
The writer body was taken from the unmatched attempt at 0x1407CD3B0; matching that writer first should give the real
inline body for this function.
